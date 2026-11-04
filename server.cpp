#include "server.h"
#include "communicator.h"
#include "data_processor.h"
#include <iostream>
#include <vector>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

Server::Server(int port_num, Logger& log_ref, Authenticator& auth_ref)
    : port(port_num), logger(log_ref), auth(auth_ref), listen_sock(-1) {}

Server::~Server() {
    if (listen_sock != -1) close(listen_sock);
}

void Server::start() {
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) throw std::runtime_error("Ошибка создания сокета");

    int opt = 1;
    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(listen_sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == -1) {
        logger.log("Критическая ошибка: bind провален", true);
        throw std::runtime_error("Bind failed");
    }

    if (listen(listen_sock, 5) == -1) throw std::runtime_error("Listen failed");
    std::cout << "Сервер ожидает подключений на порту " << port << "..." << std::endl;

    while (true) {
        sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(listen_sock, reinterpret_cast<sockaddr*>(&client_addr), &client_len);
        if (client_sock == -1) continue;

        struct timeval timeout{180, 0};
        setsockopt(client_sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

        handle_session(client_sock);
        close(client_sock);
    }
}

void Server::handle_session(int client_sock) {
    try {
        char login_buf[1024];
        std::memset(login_buf, 0, sizeof(login_buf));
        ssize_t bytes = recv(client_sock, login_buf, sizeof(login_buf) - 1, 0);
        if (bytes <= 0) return;

        std::string login(login_buf);
        if (!login.empty() && login.back() == '\n') login.pop_back();
        if (!login.empty() && login.back() == '\r') login.pop_back();

        if (!auth.user_exists(login)) {
            send(client_sock, "ERR", 3, 0);
            logger.log("Ошибка идентификации: пользователь " + login + " не найден", false);
            return;
        }

        std::string salt = auth.generate_salt();
        send(client_sock, salt.c_str(), salt.length(), 0);

        char hash_buf[41];
        std::memset(hash_buf, 0, sizeof(hash_buf));
        if (!Communicator::read_all(client_sock, hash_buf, 40)) {
            send(client_sock, "ERR", 3, 0);
            return;
        }

        if (!auth.authenticate(login, salt, std::string(hash_buf))) {
            send(client_sock, "ERR", 3, 0);
            logger.log("Ошибка аутентификации для пользователя " + login, false);
            return;
        }
        send(client_sock, "OK", 2, 0);
        logger.log("Успешная аутентификация: пользователь " + login, false);

        uint32_t num_vectors = 0;
        if (!Communicator::read_all(client_sock, &num_vectors, sizeof(num_vectors))) return;

        uint32_t num_results = num_vectors;
        send(client_sock, &num_results, sizeof(num_results), 0);

        for (uint32_t i = 0; i < num_vectors; ++i) {
            uint32_t vector_size = 0;
            if (!Communicator::read_all(client_sock, &vector_size, sizeof(vector_size))) return;

            std::vector<float> vec(vector_size);
            if (!Communicator::read_all(client_sock, vec.data(), vector_size * sizeof(float))) return;

            float res = DataProcessor::calculate_product(vec);
            
            send(client_sock, &res, sizeof(float), 0);
        }

    } catch (const std::exception& e) {
        logger.log("Ошибка сессии: " + std::string(e.what()), false);
    }
}
