/**
 * @file user_interface.h
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @brief Модуль разбора аргументов командной строки.
 */
#pragma once
#include <string>

/**
 * @class UserInterface
 * @brief Класс интерфейса командной строки с использованием библиотеки Boost.
 */
class UserInterface {
private:
    std::string config_path; ///< Путь к файлу базы клиентов.
    std::string log_path;    ///< Путь к файлу журнала работы.
    int port;                ///< Номер TCP-порта сервера.
    bool help_requested;     ///< Флаг справки (-h / --help или запуск без параметров).
public:
    /**
     * @brief Конструктор по умолчанию (порт 33333).
     */
    UserInterface();

    /**
     * @brief Выполняет парсинг параметров командной строки.
     * @param[in] argc Количество аргументов командной строки.
     * @param[in] argv Массив строк аргументов командной строки.
     * @throw boost::program_options::error При передаче неизвестных флагов.
     */
    void parse(int argc, char** argv);

    /**
     * @brief Возвращает путь к файлу конфигурации доступа.
     * @return Строка с путем к базе клиентов.
     */
    std::string get_config_path() const { return config_path; }

    /**
     * @brief Возвращает путь к файлу журнала работы.
     * @return Строка с путем к лог-файлу.
     */
    std::string get_log_path() const { return log_path; }

    /**
     * @brief Возвращает настроенный номер TCP-порта.
     * @return Целое число - номер порта.
     */
    int get_port() const { return port; }

    /**
     * @brief Проверяет, запрошен ли вывод справки.
     * @return true, если передан флаг -h/--help или программа запущена без аргументов.
     */
    bool is_help_requested() const { return help_requested; }
};

