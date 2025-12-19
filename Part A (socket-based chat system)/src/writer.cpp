#include <iostream>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd = open("/tmp/myfifo", O_WRONLY);

    std::string msg;
    std::cout << "Write message: ";
    std::getline(std::cin, msg);

    write(fd, msg.c_str(), msg.size());
    close(fd);

    return 0;
}
