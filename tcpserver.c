
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int server, client, n;
    char filename[100], buffer[1024];
    struct sockaddr_in addr;
    FILE *fp;

    server = socket(AF_INET, SOCK_STREAM, 0);

    printf("[+] Server socket created successfully.\n");

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&addr, sizeof(addr));

    listen(server, 5);

    printf("[+] Server waiting for client...\n");

    client = accept(server, NULL, NULL);

    printf("[+] Client connected.\n");

    n = recv(client, filename, sizeof(filename) - 1, 0);
    filename[n] = '\0';

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        send(client, "File not found", 14, 0);
    }
    else
    {
        while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
        {
            send(client, buffer, n, 0);
        }

        fclose(fp);
    }

    printf("[+] File transfer completed.\n");
    printf("[+] Closing the connection.\n");

    close(client);
    close(server);

    return 0;
}
