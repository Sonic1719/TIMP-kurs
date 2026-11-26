/**
 * @file logger.h
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @brief Модуль ведения журнала работы сервера.
 */
#pragma once
#include <string>

/**
 * @class Logger
 * @brief Класс для записи событий и ошибок в файл журнала.
 * @details Формирует записи с отметкой времени и уровнем критичности ([CRITICAL] или [NON-CRITICAL]).
 */
class Logger {
private:
    std::string log_path; ///< Путь к файлу журнала работы.
    
    /**
     * @brief Получает текущее системное время.
     * @return Строка с датой и временем в формате YYYY-MM-DD HH:MM:SS.
     */
    std::string get_current_time();
public:
    /**
     * @brief Конструктор класса Logger.
     * @param[in] path Путь к файлу журнала (по умолчанию "/var/log/vcalc.log").
     */
    explicit Logger(std::string path = "/var/log/vcalc.log");

    /**
     * @brief Записывает сообщение в файл журнала.
     * @param[in] message Текст сообщения об ошибке или событии.
     * @param[in] is_critical Флаг критичности ошибки (true — критическая, false — некритическая).
     */
    void log(const std::string& message, bool is_critical = false);
};

