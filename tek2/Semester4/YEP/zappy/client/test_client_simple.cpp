#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/select.h>

#define BUFFER_SIZE 1024

void print_usage(const char *prog_name)
{
    printf("Usage: %s [port] [host]\n", prog_name);
    printf("  port: server port (default: 8081)\n");
    printf("  host: server host (default: localhost)\n");
}

int set_socket_nonblocking(int sockfd)
{
    int flags = fcntl(sockfd, F_GETFL, 0);
    if (flags < 0)
        return -1;
    return fcntl(sockfd, F_SETFL, flags | O_NONBLOCK);
}

void read_all_from_server(int sock)
{
    char buffer[BUFFER_SIZE];
    ssize_t len;

    while (1) {
        len = read(sock, buffer, sizeof(buffer) - 1);
        if (len < 0) {
            if (errno == EWOULDBLOCK || errno == EAGAIN)
                break; // No more data now
            perror("read");
            break;
        } else if (len == 0) {
            printf("\nServer disconnected\n");
            exit(0); // Exit the program on server disconnect
        }
        buffer[len] = '\0';
        printf("%s", buffer);
        fflush(stdout);
    }
}

int main(int argc, char **argv)
{
    int sock;
    struct sockaddr_in serv_addr;
    char input[BUFFER_SIZE];
    int port = 8081;
    const char *host = "localhost";

    if (argc >= 2) {
        port = atoi(argv[1]);
        if (port <= 0 || port > 65535) {
            fprintf(stderr, "Error: Invalid port %s\n", argv[1]);
            print_usage(argv[0]);
            return 1;
        }
    }
    if (argc >= 3)
        host = argv[2];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, host, &serv_addr.sin_addr) <= 0) {
        if (strcmp(host, "localhost") == 0) {
            serv_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        } else {
            fprintf(stderr, "Error: Invalid address %s\n", host);
            close(sock);
            return 1;
        }
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        close(sock);
        return 1;
    }

    if (set_socket_nonblocking(sock) < 0) {
        perror("fcntl");
        close(sock);
        return 1;
    }

    printf("Connected to server %s:%d\n", host, port);
    read_all_from_server(sock); // Read any welcome message

    printf("Enter commands (or 'quit' to exit):\n");

    while (1) {
        fd_set readfds;
        int maxfd = (sock > STDIN_FILENO) ? sock : STDIN_FILENO;

        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds); // watch stdin for user input
        FD_SET(sock, &readfds);         // watch socket for server data

        int activity = select(maxfd + 1, &readfds, NULL, NULL, NULL);

        if (activity < 0) {
            perror("select");
            break;
        }

        // If server sent data
        if (FD_ISSET(sock, &readfds)) {
            read_all_from_server(sock);
        }

        // If user typed something
        if (FD_ISSET(STDIN_FILENO, &readfds)) {
            if (!fgets(input, sizeof(input), stdin)) {
                printf("\nEnd of input detected. Exiting.\n");
                break;
            }
            // Remove trailing newline
            input[strcspn(input, "\n")] = 0;

            if (strcmp(input, "quit") == 0) {
                printf("Quitting...\n");
                break;
            }

            ssize_t sent = send(sock, input, strlen(input), 0);
            if (sent < 0) {
                perror("send");
                break;
            }
        }
    }

    close(sock);
    printf("Disconnected\n");
    return 0;
}