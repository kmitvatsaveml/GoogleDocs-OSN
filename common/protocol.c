#include "common.h"

/* Initialize protocol message */
void protocol_init(ProtocolMsg *msg, MessageType type) {
    msg->type = type;
    memset(msg->data, 0, sizeof(msg->data));
}

/* Set field in protocol message (key=value format) */
void protocol_set_field(ProtocolMsg *msg, const char *key, const char *value) {
    char escaped_value[MAX_BUFFER_SIZE / 2];
    escape_string(value, escaped_value, sizeof(escaped_value));
    
    char field[MAX_BUFFER_SIZE / 2];
    snprintf(field, sizeof(field), "%s=%s|", key, escaped_value);
    
    if (strlen(msg->data) + strlen(field) < MAX_BUFFER_SIZE - 1) {
        strcat(msg->data, field);
    }
}

/* Set integer field */
void protocol_set_int(ProtocolMsg *msg, const char *key, int value) {
    char val_str[32];
    snprintf(val_str, sizeof(val_str), "%d", value);
    protocol_set_field(msg, key, val_str);
}

/* Get field value from protocol message */
const char* protocol_get_field(const ProtocolMsg *msg, const char *key) {
    static char result[MAX_BUFFER_SIZE / 4];
    result[0] = '\0';
    
    /* Search for "key=" in data */
    char search_key[MAX_FILENAME + 2];
    snprintf(search_key, sizeof(search_key), "%s=", key);
    
    const char *pos = strstr(msg->data, search_key);
    if (!pos) return result;
    
    pos += strlen(search_key);
    
    /* Extract value until unescaped '|' */
    const char *end = pos;
    while (*end) {
        if (*end == '\\' && *(end + 1)) {
            end += 2;  /* Skip escaped character */
        } else if (*end == '|') {
            break;  /* Found unescaped delimiter */
        } else {
            end++;
        }
    }
    
    int len = end - pos;
    if (len >= (int)sizeof(result)) len = sizeof(result) - 1;
    
    strncpy(result, pos, len);
    result[len] = '\0';
    
    /* Unescape */
    char temp[MAX_BUFFER_SIZE / 4];
    unescape_string(result, temp, sizeof(temp));
    strcpy(result, temp);
    
    return result;
}

/* Get integer field */
int protocol_get_int(const ProtocolMsg *msg, const char *key) {
    const char *val = protocol_get_field(msg, key);
    return val[0] ? atoi(val) : 0;
}

/* Serialize protocol message */
int protocol_serialize(const ProtocolMsg *msg, char *buffer, int maxlen) {
    int written = snprintf(buffer, maxlen, "%d|%s", (int)msg->type, msg->data);
    return (written > 0 && written < maxlen) ? written : -1;
}

/* Deserialize protocol message */
int protocol_deserialize(const char *buffer, ProtocolMsg *msg) {
    if (!buffer || !msg) return 0;
    
    /* Parse message type */
    const char *pipe = strchr(buffer, '|');
    if (!pipe) return 0;
    
    char type_str[16];
    int type_len = pipe - buffer;
    if (type_len >= (int)sizeof(type_str)) return 0;
    
    strncpy(type_str, buffer, type_len);
    type_str[type_len] = '\0';
    msg->type = (MessageType)atoi(type_str);
    
    /* Copy remaining data */
    strncpy(msg->data, pipe + 1, sizeof(msg->data) - 1);
    msg->data[sizeof(msg->data) - 1] = '\0';
    
    return 1;
}

/* Send protocol message */
int protocol_send(SOCKET sock, const ProtocolMsg *msg) {
    char buffer[MAX_BUFFER_SIZE];
    int len = protocol_serialize(msg, buffer, sizeof(buffer));
    if (len < 0) return 0;
    
    return send_msg(sock, buffer) > 0;
}

/* Receive protocol message */
int protocol_recv(SOCKET sock, ProtocolMsg *msg) {
    char buffer[MAX_BUFFER_SIZE];
    int len = recv_msg(sock, buffer, sizeof(buffer));
    if (len < 0) return 0;
    
    return protocol_deserialize(buffer, msg);
}
