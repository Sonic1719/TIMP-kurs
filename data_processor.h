/**
 * @file data_processor.h
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @brief Модуль математической обработки числовых векторов.
 */
#pragma once
#include <vector>

/**
 * @class DataProcessor
 * @brief Класс для выполнения вычислений над векторами чисел с плавающей точкой.
 */
class DataProcessor {
public:
    /**
     * @brief Вычисляет произведение элементов вектора типа float.
     * @details Промежуточные вычисления производятся в типе double для отслеживания переполнения.
     * @param[in] vec Входной вектор чисел типа float.
     * @return Произведение элементов вектора. При переполнении вверх возвращает +inf, при переполнении вниз — -inf, для пустого вектора — 0.0f.
     */
    static float calculate_product(const std::vector<float>& vec);
};

