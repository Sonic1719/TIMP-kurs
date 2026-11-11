#include <UnitTest++/UnitTest++.h>
#include <fstream>
#include <cstdio>
#include "../logger.h"

SUITE(LoggerModule) {
    // Тест 1.1
    TEST(Test_1_1_Log) {
        std::remove("test_l.log");
        Logger logger("test_l.log");
        logger.log("Init");
        std::ifstream f("test_l.log");
        CHECK(f.is_open());
        std::remove("test_l.log");
    }

    // Тест 2.1
    TEST(Test_2_1_Log) {
        std::remove("test_l.log");
        Logger logger("test_l.log");
        logger.log("TestMessage", false);
        std::ifstream f("test_l.log");
        std::string line;
        std::getline(f, line);
        CHECK(line.find("[NON-CRITICAL]") != std::string::npos);
        CHECK(line.find("TestMessage") != std::string::npos);
        std::remove("test_l.log");
    }

    // Тест 2.2
    TEST(Test_2_2_Log) {
        std::remove("test_l.log");
        Logger logger("test_l.log");
        logger.log("CritError", true);
        std::ifstream f("test_l.log");
        std::string line;
        std::getline(f, line);
        CHECK(line.find("[CRITICAL]") != std::string::npos);
        std::remove("test_l.log");
    }
}
