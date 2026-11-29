#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9001

int main()
{
    int clientSocket;
    struct sockaddr_in serverAddr = {0};
    char filename[256];
    char response[2049];

    // Create socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0)
    {
        perror("Socket error");
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(clientSocket,
        (struct sockaddr *)&serverAddr,
        sizeof(serverAddr)) < 0)
    {
        perror("Connection failed");
        close(clientSocket);
        return 1;
    }

    // Enter filename
    printf("Enter file name: ");

    if (fgets(filename, sizeof(filename), stdin) == NULL)
    {
        close(clientSocket);
        return 1;
    }

    // Send filename
    int total = 0;
    int length = strlen(filename);

    while (total < length)
    {
        int n = send(clientSocket, filename + total,
                     length - total, 0);

        if (n <= 0)
        {
            close(clientSocket);
            return 1;
        }

        total += n;
    }

    shutdown(clientSocket, SHUT_WR);

    // Receive response
    printf("\nServer response:\n");

    int bytesReceived;

    while ((bytesReceived = recv(clientSocket,
           response, sizeof(response) - 1, 0)) > 0)
    {
        response[bytesReceived] = '\0';
        printf("%s", response);
    }

    if (bytesReceived < 0)
        perror("Receive error");

    printf("\n");

    close(clientSocket);

    return 0;
}