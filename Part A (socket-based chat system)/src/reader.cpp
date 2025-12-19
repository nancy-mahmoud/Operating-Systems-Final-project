#include <iostream>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int fd = open("/tmp/myfifo", O_RDONLY);

    char buffer[200];
    read(fd, buffer, sizeof(buffer));

    std::cout << "Received: " << buffer << "\n";
    close(fd);

    return 0;
}
