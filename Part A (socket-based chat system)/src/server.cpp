// server_windows.cpp
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

void print_wsa_error(const std::string &prefix) {
    int err = WSAGetLastError();
    LPVOID msgBuf = nullptr;
    FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&msgBuf, 0, nullptr
    );
    std::cerr << prefix << " (code " << err << "): " << (msgBuf ? (char*)msgBuf : "Unknown") << std::endl;
    if (msgBuf) LocalFree(msgBuf);
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        print_wsa_error("WSAStartup failed");
        return 1;
    }

    SOCKET server_socket = INVALID_SOCKET, client_socket = INVALID_SOCKET;
    char buffer[1024];
    sockaddr_in server_addr{}, client_addr{};
    int client_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_socket == INVALID_SOCKET) {
        print_wsa_error("socket failed");
        WSACleanup();
        return 1;
    }

    BOOL opt = TRUE;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt)) == SOCKET_ERROR) {
        print_wsa_error("setsockopt");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        print_wsa_error("bind failed");
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    if (listen(server_socket, 1) == SOCKET_ERROR) {
        print_wsa_error("listen failed");
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    std::cout << "Server running... Waiting for connection on port 8080\n";

    client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_len);
    if (client_socket == INVALID_SOCKET) {
        print_wsa_error("accept failed");
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    char* client_ip = inet_ntoa(client_addr.sin_addr);

    std::cout << "Client connected from " << client_ip << ":" << ntohs(client_addr.sin_port) << "\n";

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes == SOCKET_ERROR) {
            print_wsa_error("recv failed");
            break;
        }
        if (bytes == 0) {
            std::cout << "Client disconnected\n";
            break;
        }
        buffer[bytes] = '\0';
        std::cout << "Client: " << buffer << std::endl;

        std::cout << "You: ";
        std::string reply;
        if (!std::getline(std::cin, reply)) break;
        if (reply.empty()) reply = "\n";

        if (send(client_socket, reply.c_str(), static_cast<int>(reply.size()), 0) == SOCKET_ERROR) {
            print_wsa_error("send failed");
            break;
        }
    }

    closesocket(client_socket);
    closesocket(server_socket);
    WSACleanup();
    return 0;
}
