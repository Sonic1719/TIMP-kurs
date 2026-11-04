#pragma once
#include <string>
#include "user_database.h"
#include "logger.h"

class Authenticator {
private:
    UserDatabase& db;
    Logger& logger;
public:
    Authenticator(UserDatabase& db_ref, Logger& log_ref);
    std::string generate_salt();
    bool user_exists(const std::string& login);
    bool authenticate(const std::string& login, const std::string& salt16, const std::string& client_hash);
};
