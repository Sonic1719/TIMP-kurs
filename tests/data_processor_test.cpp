#include <UnitTest++/UnitTest++.h>
#include <vector>
#include <cmath>
#include "../data_processor.h"

SUITE(DataProcessorModule) {
    // Тест 1.1
    TEST(Test_1_1_Calc) {
        std::vector<float> vec = {2.0f, 3.0f, 4.0f};
        CHECK_CLOSE(24.0f, DataProcessor::calculate_product(vec), 0.0001f);
    }

    // Тест 1.2
    TEST(Test_1_2_Calc) {
        std::vector<float> vec = {-2.0f, 5.0f};
        CHECK_CLOSE(-10.0f, DataProcessor::calculate_product(vec), 0.0001f);
    }

    // Тест 1.3
    TEST(Test_1_3_Calc) {
        std::vector<float> vec = {67.0f};
        CHECK_CLOSE(67.0f, DataProcessor::calculate_product(vec), 0.0001f);
    }

    // Тест 2.1
    TEST(Test_2_1_Calc) {
        std::vector<float> vec = {3e38f, 10.0f};
        float res = DataProcessor::calculate_product(vec);
        CHECK(std::isinf(res) && res > 0);
    }

    // Тест 2.2
    TEST(Test_2_2_Calc) {
        std::vector<float> vec = {-3e38f, 10.0f};
        float res = DataProcessor::calculate_product(vec);
        CHECK(std::isinf(res) && res < 0);
    }

    // Тест 3.1
    TEST(Test_3_1_Calc) {
        std::vector<float> vec;
        CHECK_CLOSE(0.0f, DataProcessor::calculate_product(vec), 0.0001f);
    }
}
