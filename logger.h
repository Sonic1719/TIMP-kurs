#pragma once
#include <string>

class Logger {
private:
    std::string log_path;
    std::string get_current_time();
public:
    explicit Logger(std::string path = "/var/log/vcalc.log");
    void log(const std::string& message, bool is_critical = false);
};
