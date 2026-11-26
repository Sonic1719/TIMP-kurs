/**
 * @file user_database.h
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @brief Модуль управления базой учетных записей клиентов.
 */
#pragma once
#include <string>
#include <map>
#include "logger.h"

/**
 * @class UserDatabase
 * @brief Класс для загрузки и поиска учетных данных пользователей (логин:пароль).
 */
class UserDatabase {
private:
    std::map<std::string, std::string> credentials; ///< Ассоциативный массив хранения пар «логин — пароль».
    Logger& logger; ///< Ссылка на объект журнала для фиксации ошибок загрузки.
public:
    /**
     * @brief Конструктор, загружающий базу клиентов из текстового файла при старте сервера.
     * @param[in] path Путь к файлу конфигурации доступа.
     * @param[in] log_ref Ссылка на экземпляр класса Logger.
     * @throw DatabaseError Если файл базы клиентов не удалось открыть.
     */
    UserDatabase(const std::string& path, Logger& log_ref);

    /**
     * @brief Извлекает пароль пользователя по его логину.
     * @param[in] login Идентификатор клиента.
     * @param[out] password Строка, в которую записывается найденный пароль.
     * @return true, если пользователь найден в базе; false — в противном случае.
     */
    bool get_password(const std::string& login, std::string& password);
};

