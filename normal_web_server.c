#include "normal_web_server.h"
#include <time.h>
#include <signal.h>
#include <ctype.h>
#include <errno.h>

int nServerFD = 0;                   // File descriptor for the server socket
struct sockaddr_in addr = {0};      // Server socket address structure
int addrLen = 0;                     // Length of the address struct

int main(int argc, char *argv[]) {
    // Ensure port number is provided
    if(argc < 2) {
        printf("Need a port number to continue\n");
        exit(EXIT_FAILURE);
    }

    int port = atoi(argv[1]); // Convert port number from string to integer

    signal(SIGINT, signal_handler); // Attach signal handler for SIGINT

    // Initialize TCP socket and start processing connections
    if(TCPSocket(port)) {
        proccess();
    }

    return 0;
}

// Creates and binds a TCP socket to the specified port
int TCPSocket(int port) {
    nServerFD = socket(AF_INET, SOCK_STREAM, 0); // Create a TCP socket

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    addrLen = sizeof(addr);

    if(nServerFD == 0) {
        printf("Cannot create socket\n");
        exit(EXIT_FAILURE);
    }

    memset(addr.sin_zero, '\0', sizeof(addr.sin_zero)); // Clear padding bytes

    // Bind the socket to the specified port
    int res = bind(nServerFD, (struct sockaddr *)&addr, (socklen_t)addrLen);
    if(res < 0) {
        printf("Error binding socket\n");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections (max 5 pending)
    if(listen(nServerFD, 5) < 0) {
        printf("An error has occurred while listen()\n");
        exit(EXIT_FAILURE);
    }

    printf("Ready for connection\n");
    return 1;
}

// Handles incoming HTTP requests and sends appropriate responses
void proccess() {
    int clientFD = 0;

    // Default HTTP responses
    char* okResp = "HTTP/1.1 200 OK\nAccept-Ranges: bytes\nContent-Type:text/text\nConnection: keep-alive\n\n\0";
    char* nFoundResp =  "HTTP/1.1 404 Not Found\nAccept-Ranges: bytes\nContent-Type:text/text\nConnection: close\n\n\0";
    char* invalid = "Invalid method or Empty cmd\n";

    while(1){
        char buff[1024];                   // Receive buffer
        char respMsg[MAX_TCP_PACKETLEN];  // Full HTTP response
        char url[1024];                    // Extracted URL
        char cmd[800];                     // Command to execute

        // Accept new connection
        clientFD = accept(nServerFD, (struct sockaddr *)&addr, (socklen_t *)&addrLen);
        if(clientFD < 0) {
            printf("Connection error\n");
            exit(EXIT_FAILURE);
        }

        printf("Connection stablished\n");

        // Default response is 404 Not Found
        strcpy(respMsg, nFoundResp);
        strcat(respMsg, invalid);

        // Read client request into buffer
        if(recv(clientFD, buff, sizeof(buff), 0) == -1){
            printf("Error receiving data\n");
            goto send_resp;
        }

        // Check if it's a valid GET request and contains "/exec/"
        int x = strncmp("GET", buff, strlen("GET"));
        char* exec = strstr(buff, "/exec/");

        if(x != 0 && exec == NULL){
            goto send_resp;
        }
        else if (x == 0 && exec != NULL){
            // Extract URL from the request
            get_url(buff, url);

            if (strlen(url) == 0 || strlen(exec) == 0) {
                goto send_resp;
            }
            strcat(url, "\0");

            // Decode URL to command
            get_command(url, cmd);
            char temp[strlen(cmd)];
            memset(temp, '\0', sizeof(temp));

            // Remove "/exec/" prefix and redirect stderr to stdout
            strip_exec(cmd, temp);
            strcat(temp, " 2>&1");
            printf("cmd is: %s\n", temp);

            // Execute the command and capture output
            FILE* f = popen(temp, "r");

            if(f != NULL) {
                char temp_buff[MAX_TCP_PACKETLEN];
                printf("Preparing resp\n");
                memset(respMsg, '\0', sizeof(respMsg));
                strcpy(respMsg, okResp);
                while (fgets(temp_buff, MAX_TCP_PACKETLEN - 1, f) != NULL) {
                    if((strlen(respMsg) + strlen(temp_buff)) < MAX_TCP_PACKETLEN){
                        strcat(respMsg, temp_buff);
                    } 
                }
                memset(temp_buff, 0, MAX_TCP_PACKETLEN);
            } 
            pclose(f);
        }

    send_resp:
        // Send response to client
        printf("sending response:\n%s", respMsg);
        send(clientFD, respMsg, strlen(respMsg), 0);

        // Cleanup
        memset(buff, '\0', sizeof(buff));
        memset(url, '\0', sizeof(url));
        memset(cmd, '\0', sizeof(cmd));
        memset(respMsg, '\0', sizeof(respMsg));
        shutdown(clientFD, SHUT_RDWR);
        continue;
    }
    return;
}

// Extracts the URL path from a GET request line
void get_url(char* src, char* dest) {
    int j = 0;
    for(int i = 4; i<strlen(src); i++) {
        if(src[i] == ' '){
            break;
        }
        dest[j] = src[i];
        j++;
    }

    // Convert URL path to lowercase
    for(j = 0; j<strlen(dest); j++) {
        if(isalpha(dest[j])) {
            dest[j] = tolower(dest[j]);
        }
    }
    printf("\nGot url: %s\n", dest);
    return;
}

// Decodes URL-encoded characters and spaces to reconstruct the original command
void get_command(char* url, char* cmd) {
    int j = 0;
    for(int i = 0; i<=strlen(url); i++) {
        if(url[i] == '+') {
            cmd[j] = ' ';
            j++;
        } else if(url[i] == '%') {
            char a = url[i+1], b = url[i+2];
            if(isxdigit(a) && isxdigit(b)) {
                int high = (isdigit(a) ? a - '0' : tolower(a) - 'a' + 10);
                int low = (isdigit(b) ? b - '0' : tolower(b) - 'a' + 10);
                cmd[j++] = (16 * high) + low;
                i += 2;
            }
        } else {
            cmd[j++] = url[i];
        }
    }
    return;
}

// Removes the "/exec/" part from the beginning of the URL path
void strip_exec(char* cmd, char* str) {
    int j = 5; // start after "/exec"
    for(int i = 0; j + 1 < strlen(cmd); i++, j++) {
        str[i] = cmd[j + 1];
    }
    return;
}

// Signal handler to close the socket and clean up on termination
void signal_handler(int sigint) {
    printf("\n\nBye bye!\n\n");
    shutdown(nServerFD, SHUT_RDWR);
    exit(EXIT_SUCCESS);
}
