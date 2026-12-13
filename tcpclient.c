
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main()
{
    int sock, n;
    char filename[100], buffer[1024];
    struct sockaddr_in server;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    printf("[+] Client socket created successfully.\n");

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("[+] Connected to Server.\n");

    printf("\nEnter the source file name: ");
    scanf("%99s", filename);

    send(sock, filename, strlen(filename), 0);

    printf("\nFile contents received:\n\n");

    while ((n = recv(sock, buffer, sizeof(buffer), 0)) > 0)
    {
        fwrite(buffer, 1, n, stdout);
    }

    printf("\n\n[+] Closing the connection.\n");

    close(sock);

    return 0;
}
