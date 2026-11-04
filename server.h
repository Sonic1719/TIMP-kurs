#pragma once
#include <string>
#include "logger.h"
#include "authenticator.h"

class Server {
private:
    int port;
    Logger& logger;
    Authenticator& auth;
    int listen_sock;
    void handle_session(int client_sock);
public:
    Server(int port_num, Logger& log_ref, Authenticator& auth_ref);
    ~Server();
    void start();
};
