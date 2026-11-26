/**
 * @file communicator.h
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @brief Вспомогательный модуль сетевого обмена.
 */
#pragma once
#include <cstddef>

/**
 * @class Communicator
 * @brief Класс для гарантированного чтения заданного объема байт из TCP-сокета.
 */
class Communicator {
public:
    /**
     * @brief Считывает из сокета ровно size байт.
     * @details Блокирует выполнение до получения всех данных, разрыва соединения или истечения таймаута.
     * @param[in] sock Дескриптор клиентского сокета.
     * @param[out] buffer Указатель на буфер памяти для записи данных.
     * @param[in] size Нужное количество байт для чтения.
     * @return true, если все байты успешно прочитаны; false — при обрыве связи, таймауте или ошибке сокета.
     */
    static bool read_all(int sock, void* buffer, size_t size);
};

