
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int server, n;
    char buffer[1024];
    struct sockaddr_in addr, client;
    socklen_t len = sizeof(client);

    server = socket(AF_INET, SOCK_DGRAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&addr, sizeof(addr));

    printf("Server waiting for client...\n");

    n = recvfrom(server, buffer, sizeof(buffer) - 1, 0,
                 (struct sockaddr *)&client, &len);

    buffer[n] = '\0';

    printf("Data received from client: %s\n", buffer);
    printf("[+]. connection closed ....");
    close(server);

    return 0;
}
