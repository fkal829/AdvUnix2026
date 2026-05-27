// fork echo server that handles multiple clients concurrently by using fork()

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>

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

    while(1) {
        // Accept incoming connection // accept 되면 서버 프로세스에서 f.d table이 완성됨 (server_fd, client_fd) -> fork 하면 부모 프로세스와 자식 프로세스가 f.d table을 공유하게 됨 -> accept는 부모 프로세스에서 계속해서 호출되고, 자식 프로세스는 클라이언트와 통신을 담당하게 됨
        client_len = sizeof(client_addr);
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            continue; // Accept 실패 시 계속해서 다음 연결을 기다림
        }
        printf("Connection accepted from %s:%d.\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Fork a new process to handle the client
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            close(client_fd); // Fork 실패 시 클라이언트 소켓 닫기
            continue;
        } else if (pid == 0) { // Child process
            close(server_fd); // Child process는 서버 소켓을 닫음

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
            close(client_fd); // 클라이언트 소켓 닫기
            exit(0); // 자식 프로세스 종료
        } else { // Parent process
            close(client_fd); // Parent process는 클라이언트 소켓을 닫음
            // Optionally, wait for child processes to prevent zombies
            // waitpid(pid, NULL, 0); // 자식 프로세스가 종료될 때까지 기다림 (필요에 따라 사용)
        }
    }
    // Close the server socket (이 코드는 실제로 도달하지 않음)
    close(server_fd);
    return 0;
}