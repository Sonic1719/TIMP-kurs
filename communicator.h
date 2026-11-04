#pragma once
#include <cstddef>

class Communicator {
public:
    static bool read_all(int sock, void* buffer, size_t size);
};
