
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main()
{
    int client;
    char buffer[1024];
    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    client = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter data: ");
    scanf(" %1023[^\n]", buffer);

    sendto(client, buffer, strlen(buffer), 0,
           (struct sockaddr *)&server, len);

    printf("Data sent to server successfully.\n");

    close(client);

    return 0;
}
