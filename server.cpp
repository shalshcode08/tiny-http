#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <iostream>
#include <cstring>
#include <cerrno>

int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        std::cerr << "Failed to create socket: " << strerror(errno) << "\n";
        return 1;
    }
    std::cout << "Socket created, fd = " << server_fd << "\n";

    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    int bind_result = bind(server_fd, (sockaddr *)&addr, sizeof(addr));
    if (bind_result == -1)
    {
        std::cerr << "Failed to bind socket: " << strerror(errno) << "\n";
        close(server_fd);
        return 1;
    }
    std::cout << "Bound to port 8080\n";

    int lister_result = listen(server_fd, 10);
    if (lister_result == -1)
    {
        std::cerr << "Failed to listen on socket: " << strerror(errno) << "\n";
        close(server_fd);
        return 1;
    }
    std::cout << "Listening for connections on http://localhost:8080\n";

    while (true)
    {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd == -1)
        {
            std::cerr << "Failed to accept connection: " << strerror(errno) << "\n";
            continue;
        }
        std::cout << "Accepted connection, client fd = " << client_fd << "\n";

        char buffer[4096] = {0};
        ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read == 0)
        {
            std::cout << "Client disconnected before sending data\n";
            close(client_fd);
            continue;
        }
        if (bytes_read == -1)
        {
            std::cerr << "Failed to read from client: " << strerror(errno) << "\n";
            close(client_fd);
            continue;
        }
        std::cout << "Received " << bytes_read << " bytes:\n";
        std::cout << "---\n"
                  << buffer << "---\n";

        std::string body = "<h1>Hello, from the tiny-http server!</h1>";
        std::string response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
           "Content-Length: " + std::to_string(body.size()) + "\r\n"
            "\r\n" +
            body;
        ssize_t bytes_sent = send(client_fd, response.c_str(), response.size(), 0);
        if (bytes_sent == -1)
        {
            std::cerr << "Failed to send response: " << strerror(errno) << "\n";
            close(client_fd);
            continue;
        }
        std::cout << "Sent response, bytes sent = " << bytes_sent << "\n";
        close(client_fd);
    }
    close(server_fd);
    return 0;
}