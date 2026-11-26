/**
 * @file server.h
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @brief Основной модуль сетевого TCP-сервера.
 */
#pragma once
#include <string>
#include "logger.h"
#include "authenticator.h"

/**
 * @class Server
 * @brief Однопоточный TCP-сервер для аутентификации клиентов и обработки числовых векторов.
 */
class Server {
private:
    int port;            ///< Номер прослушиваемого TCP-порта.
    Logger& logger;      ///< Ссылка на модуль логирования.
    Authenticator& auth; ///< Ссылка на модуль аутентификации.
    int listen_sock;     ///< Дескриптор сокета.

    /**
     * @brief Обрабатывает сеанс взаимодействия с одним подключившимся клиентом.
     * @details Выполняет идентификацию, аутентификацию, прием векторов, расчет произведений и отправку результатов.
     * @param[in] client_sock Дескриптор сокета подключенного клиента.
     */
    void handle_session(int client_sock);
public:
    /**
     * @brief Конструктор сетевого сервера.
     * @param[in] port_num TCP-порт для приема входящих соединений.
     * @param[in] log_ref Ссылка на объект Logger.
     * @param[in] auth_ref Ссылка на объект Authenticator.
     */
    Server(int port_num, Logger& log_ref, Authenticator& auth_ref);

    /**
     * @brief Деструктор сервера, закрывающий слушающий сокет.
     */
    ~Server();

    /**
     * @brief Инициализирует сокет, адрес и запускает бесконечный цикл приема клиентов.
     * @throw std::runtime_error При критических ошибках создания сокета, bind или listen.
     */
    void start();
};


