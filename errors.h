#pragma once
#include <stdexcept>
#include <string>

class ServerError : public std::runtime_error {
public:
    explicit ServerError(const std::string& msg) : std::runtime_error(msg) {}
};

class DatabaseError : public ServerError {
public:
    explicit DatabaseError(const std::string& msg) : ServerError(msg) {}
};

class AuthError : public ServerError {
public:
    explicit AuthError(const std::string& msg) : ServerError(msg) {}
};
