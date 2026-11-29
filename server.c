#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 9001
#define MAX_SIZE 2048

// Send the complete response
void sendResponse(int clientSocket, char *message, int length)
{
    int total = 0;

    while (total < length)
    {
        int n = send(clientSocket, message + total,
                     length - total, 0);

        if (n <= 0)
            return;

        total += n;
    }
}

int main()
{
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr = {0};

    // Create server socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0)
    {
        perror("Socket error");
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(serverSocket,
        (struct sockaddr *)&serverAddr,
        sizeof(serverAddr)) < 0)
    {
        perror("Bind error");
        close(serverSocket);
        return 1;
    }

    // Listen for connections
    if (listen(serverSocket, 5) < 0)
    {
        perror("Listen error");
        close(serverSocket);
        return 1;
    }

    printf("Server is running on port %d\n", PORT);

    while (1)
    {
        clientSocket = accept(serverSocket, NULL, NULL);

        if (clientSocket < 0)
            continue;

        char filename[256] = {0};
        char content[MAX_SIZE + 1];
        char ch;
        int length = 0;
        int invalid = 0;
        int n;

        // Receive filename
        while ((n = recv(clientSocket, &ch, 1, 0)) > 0)
        {
            if (ch == '\n')
                break;

            if (length >= 255 || ch == '\0')
                invalid = 1;
            else
                filename[length++] = ch;
        }

        printf("Requested file: %s\n", filename);

        char *error = NULL;

        // Check filename
        if (invalid || n < 0 || length == 0 ||
            strchr(filename, '/') != NULL ||
            strchr(filename, '\\') != NULL ||
            strstr(filename, "..") != NULL)
        {
            error = "Error: Invalid file name.";
        }
        else
        {
            FILE *file = fopen(filename, "r");

            if (file == NULL)
            {
                error = "Error: File not found.";
            }
            else
            {
                // Read up to 2049 bytes
                int size = fread(content, 1,
                                 MAX_SIZE + 1, file);

                if (ferror(file))
                {
                    error = "Error: Cannot read file.";
                }
                else if (size > MAX_SIZE)
                {
                    error = "Error: File exceeds 2048 characters.";
                }
                else if (memchr(content, '\0', size) != NULL)
                {
                    error = "Error: Invalid text file.";
                }
                else
                {
                    sendResponse(clientSocket, content, size);
                    printf("File sent successfully.\n");
                }

                fclose(file);
            }
        }

        if (error != NULL)
        {
            sendResponse(clientSocket, error, strlen(error));
            printf("%s\n", error);
        }

        close(clientSocket);
    }

    close(serverSocket);
    return 0;
}