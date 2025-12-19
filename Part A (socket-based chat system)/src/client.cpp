// client_windows_debug.cpp
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

void print_wsa_error(const std::string &prefix, int err = WSAGetLastError()) {
    LPVOID msgBuf = nullptr;
    FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr,
        err,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&msgBuf,
        0,
        nullptr
    );
    std::cerr << prefix << " (code " << err << "): "
              << (msgBuf ? (char*)msgBuf : "Unknown error") << std::endl;
    if (msgBuf) LocalFree(msgBuf);
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        print_wsa_error("WSAStartup failed");
        return 1;
    }

    SOCKET sock = INVALID_SOCKET;
    sockaddr_in server{};
    const int BUF_SIZE = 2000;
    char server_reply[BUF_SIZE];
    std::string message;

    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        print_wsa_error("socket() failed");
        WSACleanup();
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    server.sin_port = htons(8080);

    std::cout << "Trying to connect to 127.0.0.1:8080 ..." << std::endl;
    if (connect(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        print_wsa_error("connect() failed");
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected. Type messages (Ctrl+D/Ctrl+Z to quit)." << std::endl;
    while (true) {
        std::cout << "You: ";
        if (!std::getline(std::cin, message)) break;
        if (message.empty()) message = "\n"; 

        int sent = send(sock, message.c_str(), static_cast<int>(message.size()), 0);
        if (sent == SOCKET_ERROR) {
            print_wsa_error("send() failed");
            break;
        }

        memset(server_reply, 0, BUF_SIZE);
        int received = recv(sock, server_reply, BUF_SIZE - 1, 0);
        if (received > 0) {
            server_reply[received] = '\0';
            std::cout << "Server: " << server_reply << std::endl;
        } else if (received == 0) {
            std::cout << "Connection closed by server." << std::endl;
            break;
        } else {
            print_wsa_error("recv() failed");
            break;
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
