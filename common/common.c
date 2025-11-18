#include "common.h"

#ifdef _WIN32
#include <direct.h>
#endif

/* Get current timestamp as string */
void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    format_time(now, buffer, size);
}

/* Format time_t to readable string */
void format_time(time_t t, char *buffer, size_t size) {
    if (t == 0) {
        snprintf(buffer, size, "N/A");
        return;
    }
    struct tm *timeinfo = localtime(&t);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", timeinfo);
}

/* Convert error code to string */
const char* error_code_str(ErrorCode code) {
    switch (code) {
        case ERR_SUCCESS: return "Success";
        case ERR_UNAUTHORIZED: return "Unauthorized access";
        case ERR_FILE_NOT_FOUND: return "File not found";
        case ERR_LOCKED: return "Resource locked by another user";
        case ERR_DENIED: return "Operation denied";
        case ERR_INVALID_INDEX: return "Invalid sentence/word index";
        case ERR_FILE_EXISTS: return "File already exists";
        case ERR_NETWORK: return "Network error";
        case ERR_SS_DOWN: return "Storage server unavailable";
        case ERR_INVALID_CMD: return "Invalid command";
        case ERR_INTERNAL: return "Internal server error";
        case ERR_USER_NOT_FOUND: return "User not registered";
        case ERR_NOT_OWNER: return "User is not the file owner";
        case ERR_NO_WRITE_ACCESS: return "No write permission";
        case ERR_NO_READ_ACCESS: return "No read permission";
        case ERR_FOLDER_NOT_FOUND: return "Folder not found";
        case ERR_CHECKPOINT_NOT_FOUND: return "Checkpoint not found";
        default: return "Unknown error";
    }
}

/* Log message to console and file */
void log_msg(const char *component, const char *message, const char *logfile) {
    char timestamp[64];
    get_timestamp(timestamp, sizeof(timestamp));
    
    char log_entry[MAX_BUFFER_SIZE];
    snprintf(log_entry, sizeof(log_entry), "[%s] [%s] %s", timestamp, component, message);
    
    /* Print to console */
    printf("%s\n", log_entry);
    
    /* Write to log file */
    if (logfile && *logfile) {
        FILE *fp = fopen(logfile, "a");
        if (fp) {
            fprintf(fp, "%s\n", log_entry);
            fclose(fp);
        }
    }
}

/* Initialize Winsock (Windows) */
int init_winsock(void) {
#ifdef _WIN32
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        fprintf(stderr, "WSAStartup failed: %d\n", result);
        return 0;
    }
#endif
    return 1;
}

/* Cleanup Winsock */
void cleanup_winsock(void) {
#ifdef _WIN32
    WSACleanup();
#endif
}

/* Create TCP socket */
SOCKET create_socket(void) {
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    return sock;
}

/* Bind socket to address */
int bind_socket(SOCKET sock, const char *ip, int port) {
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    
    if (!ip || strcmp(ip, "0.0.0.0") == 0) {
        addr.sin_addr.s_addr = INADDR_ANY;
    } else {
        addr.sin_addr.s_addr = inet_addr(ip);
    }
    
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        return 0;
    }
    return 1;
}

/* Listen on socket */
int listen_socket(SOCKET sock, int backlog) {
    if (listen(sock, backlog) == SOCKET_ERROR) {
        return 0;
    }
    return 1;
}

/* Accept connection */
SOCKET accept_connection(SOCKET sock, char *client_ip, int *client_port) {
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    SOCKET client_sock = accept(sock, (struct sockaddr*)&client_addr, &addr_len);
    
    if (client_sock != INVALID_SOCKET) {
        if (client_ip) {
            strcpy(client_ip, inet_ntoa(client_addr.sin_addr));
        }
        if (client_port) {
            *client_port = ntohs(client_addr.sin_port);
        }
    }
    
    return client_sock;
}

/* Connect to server */
int connect_to_server(SOCKET sock, const char *ip, int port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip);
    
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        return 0;
    }
    return 1;
}

/* Send data */
int send_data(SOCKET sock, const char *data, int len) {
    int total_sent = 0;
    while (total_sent < len) {
        int sent = send(sock, data + total_sent, len - total_sent, 0);
        if (sent == SOCKET_ERROR) {
            return -1;
        }
        total_sent += sent;
    }
    return total_sent;
}

/* Receive data */
int recv_data(SOCKET sock, char *buffer, int maxlen) {
    return recv(sock, buffer, maxlen, 0);
}

/* Send message with length prefix */
int send_msg(SOCKET sock, const char *msg) {
    uint32_t msg_len = htonl((uint32_t)strlen(msg));
    
    /* Send length */
    if (send_data(sock, (char*)&msg_len, sizeof(msg_len)) != sizeof(msg_len)) {
        return -1;
    }
    
    /* Send message */
    return send_data(sock, msg, strlen(msg));
}

/* Receive message with length prefix */
int recv_msg(SOCKET sock, char *buffer, int maxlen) {
    uint32_t msg_len;
    
    /* Receive length */
    int received = recv_data(sock, (char*)&msg_len, sizeof(msg_len));
    if (received != sizeof(msg_len)) {
        return -1;
    }
    
    msg_len = ntohl(msg_len);
    if (msg_len == 0 || msg_len >= (uint32_t)maxlen) {
        return -1;
    }
    
    /* Receive message */
    int total_recv = 0;
    while (total_recv < (int)msg_len) {
        int received = recv_data(sock, buffer + total_recv, msg_len - total_recv);
        if (received <= 0) {
            return -1;
        }
        total_recv += received;
    }
    
    buffer[msg_len] = '\0';
    return msg_len;
}

/* Check if file exists */
int file_exists(const char *path) {
    struct stat st;
    return (stat(path, &st) == 0);
}

/* Create directory */
int create_directory(const char *path) {
#ifdef _WIN32
    return _mkdir(path) == 0 || errno == EEXIST;
#else
    return mkdir(path, 0755) == 0 || errno == EEXIST;
#endif
}

/* Read file content */
int read_file_content(const char *path, char **content, size_t *size) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return 0;
    
    fseek(fp, 0, SEEK_END);
    long fsize = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    *content = (char*)malloc(fsize + 1);
    if (!*content) {
        fclose(fp);
        return 0;
    }
    
    size_t read_size = fread(*content, 1, fsize, fp);
    (*content)[read_size] = '\0';
    *size = read_size;
    
    fclose(fp);
    return 1;
}

/* Write file content */
int write_file_content(const char *path, const char *content, size_t size) {
    FILE *fp = fopen(path, "wb");
    if (!fp) return 0;
    
    size_t written = fwrite(content, 1, size, fp);
    fclose(fp);
    
    return (written == size);
}

/* Delete file */
int delete_file(const char *path) {
    return remove(path) == 0;
}

/* Count words in text */
int count_words(const char *text) {
    if (!text) return 0;
    
    int count = 0;
    int in_word = 0;
    
    while (*text) {
        if (isspace(*text)) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            count++;
        }
        text++;
    }
    
    return count;
}

/* Count characters in text */
int count_chars(const char *text) {
    return text ? strlen(text) : 0;
}

/* Trim whitespace */
void trim_whitespace(char *str) {
    if (!str) return;
    
    /* Trim leading */
    char *start = str;
    while (isspace(*start)) start++;
    
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
    
    /* Trim trailing */
    char *end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) {
        *end = '\0';
        end--;
    }
}

/* Split string by delimiter */
int split_string(const char *str, char delim, char **tokens, int max_tokens) {
    int count = 0;
    const char *start = str;
    
    while (*start && count < max_tokens) {
        const char *end = strchr(start, delim);
        if (!end) end = start + strlen(start);
        
        int len = end - start;
        tokens[count] = (char*)malloc(len + 1);
        strncpy(tokens[count], start, len);
        tokens[count][len] = '\0';
        count++;
        
        start = (*end) ? end + 1 : end;
    }
    
    return count;
}

/* Escape special characters */
void escape_string(const char *src, char *dest, size_t dest_size) {
    size_t j = 0;
    for (size_t i = 0; src[i] && j < dest_size - 3; i++) {
        if (src[i] == '|' || src[i] == '=' || src[i] == '\\') {
            dest[j++] = '\\';
            dest[j++] = src[i];
        } else if (src[i] == '\n') {
            dest[j++] = '\\';
            dest[j++] = 'n';
        } else if (src[i] == '\r') {
            dest[j++] = '\\';
            dest[j++] = 'r';
        } else {
            dest[j++] = src[i];
        }
    }
    dest[j] = '\0';
}

/* Unescape special characters */
void unescape_string(const char *src, char *dest, size_t dest_size) {
    size_t j = 0;
    for (size_t i = 0; src[i] && j < dest_size - 1; i++) {
        if (src[i] == '\\' && src[i+1]) {
            i++;
            if (src[i] == 'n') {
                dest[j++] = '\n';
            } else if (src[i] == 'r') {
                dest[j++] = '\r';
            } else {
                dest[j++] = src[i];
            }
        } else {
            dest[j++] = src[i];
        }
    }
    dest[j] = '\0';
}
