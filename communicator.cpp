#include "communicator.h"
#include <sys/socket.h>

bool Communicator::read_all(int sock, void* buffer, size_t size) {
    char* ptr = reinterpret_cast<char*>(buffer);
    size_t total_read = 0;
    while (total_read < size) {
        ssize_t bytes_read = recv(sock, ptr + total_read, size - total_read, 0);
        if (bytes_read <= 0) return false;
        total_read += bytes_read;
    }
    return true;
}

