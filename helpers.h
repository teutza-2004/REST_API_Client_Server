#ifndef _HELPERS_
#define _HELPERS_

#define BUFLEN 4096
#define LINELEN 1000

// parses output for simple messages
void message_print(char *msg);

// parses output for errors
void error_print(char *msg);

// concatenates 2 strings
char *concatenate(char *s1, char *s2);

// extracts status code from msg
int extract_status_code(char *msg);

// extracts cookie from msg
char *extract_cookie(char *msg);

// shows the current error
void error(const char *msg);

// adds a line to a string message
void compute_message(char *message, const char *line);

// opens a connection with server host_ip on port portno, returns a socket
int open_connection(char *host_ip, int portno, int ip_type, int socket_type, int flag);

// closes a server connection on socket sockfd
void close_connection(int sockfd);

// send a message to a server
void send_to_server(int sockfd, char *message);

// receives and returns the message from a server
char *receive_from_server(int sockfd);

// extracts and returns a JSON from a server response
char *basic_extract_json_response(char *str);

#endif
