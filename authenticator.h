/**
 * @file authenticator.h
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @brief Система идентификации и аутентификации клиентов.
 */
#pragma once
#include <string>
#include "user_database.h"
#include "logger.h"

/**
 * @class Authenticator
 * @brief Класс, реализующий аутентификацию с генерацией соли на стороне сервера.
 * @details Использует библиотеку Crypto++ для генерации 64-битной соли и вычисления хеша SHA-1.
 */
class Authenticator {
private:
    UserDatabase& db; ///< Ссылка на базу данных пользователей.
    Logger& logger;   ///< Ссылка на систему логирования.
public:
    /**
     * @brief Конструктор подсистемы аутентификации.
     * @param[in] db_ref Ссылка на базу учетных записей.
     * @param[in] log_ref Ссылка на журнал работы.
     */
    Authenticator(UserDatabase& db_ref, Logger& log_ref);

    /**
     * @brief Генерирует 64-битную соль.
     * @return Строка из 16 шестнадцатеричных символов в верхнем регистре (дополненная слева нулями).
     */
    std::string generate_salt();

    /**
     * @brief Проверяет наличие пользователя в базе данных - идентификация.
     * @param[in] login Логин клиента.
     * @return true, если логин зарегистрирован в базе; false — если не найден.
     */
    bool user_exists(const std::string& login);

    /**
     * @brief Проверяет подлинность клиента, сравнивая хеши.
     * @param[in] login Идентификатор клиента.
     * @param[in] salt16 Сгенерированная сервером строка соли.
     * @param[in] client_hash Полученный от клиента SHA-1 хеш.
     * @return true, если вычисленный хеш совпадает с присланным; false — при несовпадении или отсутствии логина.
     */
    bool authenticate(const std::string& login, const std::string& salt16, const std::string& client_hash);
};

