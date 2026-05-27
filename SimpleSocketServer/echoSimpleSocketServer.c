// Simple Echo Socket Server in C
// This server listens for incoming connections and echoes back any messages received from clients.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9000
#define BUFFER_SIZE 1024

int main(int argc, char const *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;

    socklen_t client_len;
    char buffer[BUFFER_SIZE];
    int len;

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    printf("Socket created successfully.\n");
    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // 고정된 주소를 넣으면 안됨 -> INADDR_ANY로 모든 인터페이스에서 연결을 수락하도록 설정
    server_addr.sin_port = htons(PORT);
    // Bind socket to port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    printf("Socket bound to port %d.\n", PORT);
    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d.\n", PORT);

    // Accept incoming connection
    client_len = sizeof(client_addr);
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    printf("Connection accepted from %s:%d.\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
    // accept 하고 새로운 소켓을 만듦

    // Receive and send messages
    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        len = recv(client_fd, buffer, BUFFER_SIZE, 0);
        if (len <= 0) {
            printf("Client disconnected.\n");
            break;
        }
        printf("Received message: %s\n", buffer);
        send(client_fd, buffer, len, 0); // Echo back the message
    }
    // Close the socket
    close(client_fd);
    close(server_fd);
    return 0;
}   