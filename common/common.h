#ifndef COMMON_H
#define COMMON_H

/* Platform-specific includes */
#ifdef _WIN32
    #define _WINSOCK_DEPRECATED_NO_WARNINGS
    #define _CRT_NONSTDC_NO_WARNINGS
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <io.h>
    typedef int socklen_t;
    #define strcasecmp _stricmp
    #define strncasecmp _strnicmp
    #define strdup _strdup
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <strings.h>
    #define SOCKET int
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
    #define closesocket close
#endif

/* Standard C libraries (POSIX) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <stdint.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>

/* Threading */
#ifdef _WIN32
    #include <windows.h>
    #include <process.h>
    #define pthread_t HANDLE
    #define pthread_mutex_t CRITICAL_SECTION
    #define pthread_create(thread, attr, func, arg) ((*thread = (HANDLE)_beginthreadex(NULL, 0, (unsigned int(__stdcall*)(void*))func, arg, 0, NULL)) ? 0 : -1)
    #define pthread_join(thread, retval) WaitForSingleObject(thread, INFINITE)
    #define pthread_detach(thread) CloseHandle(thread)
    #define pthread_mutex_init(mutex, attr) InitializeCriticalSection(mutex)
    #define pthread_mutex_lock(mutex) EnterCriticalSection(mutex)
    #define pthread_mutex_unlock(mutex) LeaveCriticalSection(mutex)
    #define pthread_mutex_destroy(mutex) DeleteCriticalSection(mutex)
    #define sleep(n) Sleep((n)*1000)
    #define usleep(n) Sleep((n)/1000)
    #define _mkdir(path) _mkdir(path)
#else
    #include <pthread.h>
    #include <unistd.h>
#endif

/* Constants */
#define MAX_BUFFER_SIZE 65536
#define MAX_FILENAME 256
#define MAX_USERNAME 64
#define MAX_PATH_LEN 512
#define MAX_CLIENTS 100
#define MAX_SS 50
#define MAX_FILES_PER_SS 100
#define MAX_SENTENCES_PER_FILE 1000
#define MAX_WORDS_PER_SENTENCE 500
#define MAX_ACCESS_PER_FILE 50
#define WORD_STREAM_DELAY_MS 100
#define LOG_FILE_NM "nameserver.log"
#define LOG_FILE_SS "storageserver.log"
#define LOG_FILE_CLIENT "client.log"

/* Permission Flags */
#define PERM_READ 1
#define PERM_WRITE 2

/* Error Codes */
typedef enum {
    ERR_SUCCESS = 0,
    ERR_UNAUTHORIZED = 1,
    ERR_FILE_NOT_FOUND = 2,
    ERR_LOCKED = 3,
    ERR_DENIED = 4,
    ERR_INVALID_INDEX = 5,
    ERR_FILE_EXISTS = 6,
    ERR_NETWORK = 7,
    ERR_SS_DOWN = 8,
    ERR_INVALID_CMD = 9,
    ERR_INTERNAL = 10,
    ERR_USER_NOT_FOUND = 11,
    ERR_NOT_OWNER = 12,
    ERR_NO_WRITE_ACCESS = 13,
    ERR_NO_READ_ACCESS = 14,
    ERR_FOLDER_NOT_FOUND = 15,
    ERR_CHECKPOINT_NOT_FOUND = 16
} ErrorCode;

/* Message Types */
typedef enum {
    MSG_SS_REGISTER = 100,
    MSG_CLIENT_REGISTER = 101,
    MSG_ACK = 102,
    MSG_ERROR = 103,
    
    MSG_CREATE = 200,
    MSG_DELETE = 201,
    MSG_READ = 202,
    MSG_WRITE = 203,
    MSG_WRITE_COMMIT = 204,
    MSG_VIEW = 205,
    MSG_INFO = 206,
    MSG_LIST_USERS = 207,
    MSG_STREAM = 208,
    MSG_EXEC = 209,
    MSG_UNDO = 210,
    
    MSG_ADDACCESS = 220,
    MSG_REMACCESS = 221,
    
    MSG_FILE_LIST = 225,
    MSG_FILE_INFO = 226,
    MSG_USER_LIST = 227,
    
    MSG_CREATEFOLDER = 230,
    MSG_MOVE = 231,
    MSG_VIEWFOLDER = 232,
    MSG_CHECKPOINT = 233,
    MSG_REVERT = 234,
    MSG_LISTCHECKPOINTS = 235,
    
    MSG_GET_SS_INFO = 250,
    MSG_STOP = 251,
    MSG_HEARTBEAT = 252
} MessageType;

/* Access Type */
typedef enum {
    ACCESS_NONE = 0,
    ACCESS_READ = 1,
    ACCESS_WRITE = 2
} AccessType;

/* File Metadata Structure */
typedef struct {
    char filename[MAX_FILENAME];
    char owner[MAX_USERNAME];
    time_t created;
    time_t last_modified;
    time_t last_accessed;
    char last_accessed_by[MAX_USERNAME];
    size_t size_bytes;
    int word_count;
    int char_count;
    char ss_id[64];  /* Which storage server holds this */
} FileMetadata;

/* Access Control Entry */
typedef struct {
    char username[MAX_USERNAME];
    int permissions;  /* Bitwise: PERM_READ=1, PERM_WRITE=2 */
} AccessEntry;

/* Storage Server Info */
typedef struct {
    char id[64];
    char ip[64];
    int nm_port;
    int client_port;
    char files[MAX_FILES_PER_SS][MAX_FILENAME];
    int file_count;
    int is_active;
    time_t last_heartbeat;
    SOCKET socket;
} SSInfo;

/* Client Info */
typedef struct {
    char username[MAX_USERNAME];
    char ip[64];
    int port;
    SOCKET socket;
    int is_active;
    time_t last_activity;
} ClientInfo;

/* Protocol Message (simple key-value pairs) */
typedef struct {
    MessageType type;
    char data[MAX_BUFFER_SIZE];
} ProtocolMsg;

/* Utility Functions */
void get_timestamp(char *buffer, size_t size);
void format_time(time_t t, char *buffer, size_t size);
const char* error_code_str(ErrorCode code);
void log_msg(const char *component, const char *message, const char *logfile);

/* Socket Utilities */
int init_winsock(void);
void cleanup_winsock(void);
SOCKET create_socket(void);
int bind_socket(SOCKET sock, const char *ip, int port);
int listen_socket(SOCKET sock, int backlog);
SOCKET accept_connection(SOCKET sock, char *client_ip, int *client_port);
int connect_to_server(SOCKET sock, const char *ip, int port);
int send_data(SOCKET sock, const char *data, int len);
int recv_data(SOCKET sock, char *buffer, int maxlen);
int send_msg(SOCKET sock, const char *msg);
int recv_msg(SOCKET sock, char *buffer, int maxlen);

/* Protocol Functions */
void protocol_init(ProtocolMsg *msg, MessageType type);
void protocol_set_field(ProtocolMsg *msg, const char *key, const char *value);
void protocol_set_int(ProtocolMsg *msg, const char *key, int value);
const char* protocol_get_field(const ProtocolMsg *msg, const char *key);
int protocol_get_int(const ProtocolMsg *msg, const char *key);
int protocol_serialize(const ProtocolMsg *msg, char *buffer, int maxlen);
int protocol_deserialize(const char *buffer, ProtocolMsg *msg);
int protocol_send(SOCKET sock, const ProtocolMsg *msg);
int protocol_recv(SOCKET sock, ProtocolMsg *msg);

/* File Utilities */
int file_exists(const char *path);
int create_directory(const char *path);
int read_file_content(const char *path, char **content, size_t *size);
int write_file_content(const char *path, const char *content, size_t size);
int delete_file(const char *path);
int count_words(const char *text);
int count_chars(const char *text);

/* String Utilities */
void trim_whitespace(char *str);
int split_string(const char *str, char delim, char **tokens, int max_tokens);
void escape_string(const char *src, char *dest, size_t dest_size);
void unescape_string(const char *src, char *dest, size_t dest_size);

#endif /* COMMON_H */
