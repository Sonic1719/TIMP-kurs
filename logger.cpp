#include "logger.h"
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>

Logger::Logger(std::string path) : log_path(path) {}

std::string Logger::get_current_time() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

void Logger::log(const std::string& message, bool is_critical) {
    std::ofstream log_file(log_path, std::ios_base::app);
    if (log_file.is_open()) {
        log_file << "[" << get_current_time() << "] "
                 << (is_critical ? "[CRITICAL] " : "[NON-CRITICAL] ")
                 << message << std::endl;
    }
}
