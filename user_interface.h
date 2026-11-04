#pragma once
#include <string>

class UserInterface {
private:
    std::string config_path;
    std::string log_path;
    int port;
    bool help_requested;
public:
    UserInterface();
    void parse(int argc, char** argv);
    std::string get_config_path() const { return config_path; }
    std::string get_log_path() const { return log_path; }
    int get_port() const { return port; }
    bool is_help_requested() const { return help_requested; }
};



