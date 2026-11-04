#include "user_database.h"
#include "errors.h"
#include <fstream>

UserDatabase::UserDatabase(const std::string& path, Logger& log_ref) : logger(log_ref) {
    std::ifstream file(path);
    if (!file.is_open()) {
        logger.log("Критическая ошибка: База клиентов не найдена: " + path, true);
        throw DatabaseError("Файл базы клиентов не найден.");
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        size_t pos = line.find(':');
        if (pos != std::string::npos) {
            credentials[line.substr(0, pos)] = line.substr(pos + 1);
        }
    }
}

bool UserDatabase::get_password(const std::string& login, std::string& password) {
    auto it = credentials.find(login);
    if (it == credentials.end()) return false;
    password = it->second;
    return true;
}
