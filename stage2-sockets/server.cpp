#include <iostream>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // create a socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1) {
        std::cerr << "socket() failed\n";
        return 1;
    }

    
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    
    if (bind(server_fd,
             reinterpret_cast<sockaddr*>(&server_addr),
             sizeof(server_addr)) == -1) {
        std::cerr << "bind() failed\n";
        close(server_fd);
        return 1;
    }

    
    if (listen(server_fd, 1) == -1) {
        std::cerr << "listen() failed\n";
        close(server_fd);
        return 1;
    }

    std::cout << "Waiting for a connection...\n";


    sockaddr_in client_addr{};
    socklen_t client_addr_len = sizeof(client_addr);

    int client_fd = accept(
        server_fd,
        reinterpret_cast<sockaddr*>(&client_addr),
        &client_addr_len
    );

    if (client_fd == -1) {
        std::cerr << "accept() failed\n";
        close(server_fd);
        return 1;
    }

   
    char buffer[1024];

    ssize_t bytes_received = recv(
        client_fd,
        buffer,
        sizeof(buffer) - 1,
        0
    );

    if (bytes_received == -1) {
        std::cerr << "recv() failed\n";
    } else {
        // Make the received bytes a C-string
        buffer[bytes_received] = '\0';

        // 6. Print what we received
        std::cout << "Received: " << buffer << '\n';
    }

   
    close(client_fd);
    close(server_fd);

    return 0;
}