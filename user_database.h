#pragma once
#include <string>
#include <map>
#include "logger.h"

class UserDatabase {
private:
    std::map<std::string, std::string> credentials;
    Logger& logger;
public:
    UserDatabase(const std::string& path, Logger& log_ref);
    bool get_password(const std::string& login, std::string& password);
};
