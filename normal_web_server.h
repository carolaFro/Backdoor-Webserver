#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define SUCCESS 0
#define INVALID 1
#define MAX_TCP_PACKETLEN 65535 // Maximum size of a TCP response packet

// External variables used across .c and .h
extern struct sockaddr_in addr;
extern int port;
extern int nServerFD;

// Initializes the TCP socket and prepares it to listen on the specified port
int TCPSocket(int port); 

// Extracts the requested URL path from an HTTP GET request
void get_url(char* src, char* dest);

// Handles SIGINT (Ctrl+C) to cleanly shut down the server
void signal_handler(int sigint);

// Main loop that handles incoming connections and request processing
void proccess();

// Converts URL-encoded characters to their original form and extracts the command
void get_command(char* url, char* cmd);

// Removes the "/exec/" prefix from the URL command path
void strip_exec(char* cmd, char* str);
