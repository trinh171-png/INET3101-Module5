# INET3101-Module5
Problem Statement

Create a server and a client using C. The client requests a text file, and the server sends back its content. The file cannot exceed 2048 characters.

Describe the Solution
The program uses TCP sockets and port 9001. The client sends a filename to the server. The server reads the file and sends the content back to the client. The program also handles invalid filenames, missing files, and large files.

Pros and Cons
Pros

Easy to use.

Reliable connection.

Handles common errors.

Cons

Limited file size.

Only supports text files.

Handles one client at a time.