/**
 * @file errors.h
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @brief Иерархия классов исключений сетевого сервера.
 */
#pragma once
#include <stdexcept>
#include <string>

/**
 * @class ServerError
 * @brief Базовый класс исключений сервера.
 * @details Наследуется от std::runtime_error и используется для перехвата всех критических и некритических сбоев сервера.
 */
class ServerError : public std::runtime_error {
public:
    /**
     * @brief Конструктор базового исключения.
     * @param[in] msg Текстовое описание ошибки.
     */
    explicit ServerError(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @class DatabaseError
 * @brief Исключение, возникающее при ошибках работы с базой данных клиентов.
 */
class DatabaseError : public ServerError {
public:
    /**
     * @brief Конструктор исключения базы данных.
     * @param[in] msg Текстовое описание ошибки (например, файл не найден).
     */
    explicit DatabaseError(const std::string& msg) : ServerError(msg) {}
};

/**
 * @class AuthError
 * @brief Исключение, возникающее при сбоях в подсистеме аутентификации.
 */
class AuthError : public ServerError {
public:
    /**
     * @brief Конструктор исключения аутентификации.
     * @param[in] msg Текстовое описание ошибки аутентификации.
     */
    explicit AuthError(const std::string& msg) : ServerError(msg) {}
};

