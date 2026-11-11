#include <UnitTest++/UnitTest++.h>
#include <boost/program_options.hpp>
#include "../user_interface.h"

namespace po = boost::program_options;

SUITE(UserInterfaceModule) {
    // Тест 1.1
    TEST(Test_1_1) {
        UserInterface ui;
        const char* argv[] = {"server", nullptr};
        ui.parse(1, const_cast<char**>(argv));
        CHECK_EQUAL(true, ui.is_help_requested());
    }

    // Тест 1.2
    TEST(Test_1_2) {
        UserInterface ui;
        const char* argv[] = {"server", "-h", nullptr};
        ui.parse(2, const_cast<char**>(argv));
        CHECK_EQUAL(true, ui.is_help_requested());
    }

    // Тест 1.3
    TEST(Test_1_3) {
        UserInterface ui;
        const char* argv[] = {"server", "--help", nullptr};
        ui.parse(2, const_cast<char**>(argv));
        CHECK_EQUAL(true, ui.is_help_requested());
    }

    // Тест 1.4
    TEST(Test_1_4) {
        UserInterface ui;
        const char* argv[] = {"server", "-p", "44444", "-h", nullptr};
        ui.parse(4, const_cast<char**>(argv));
        CHECK_EQUAL(true, ui.is_help_requested());
    }

    // Тест 1.5
    TEST(Test_1_5) {
        UserInterface ui;
        const char* argv[] = {"server", "--log", "test.log", "--help", nullptr};
        ui.parse(4, const_cast<char**>(argv));
        CHECK_EQUAL(true, ui.is_help_requested());
    }

    // Тест 2.1
    TEST(Test_2_1) {
        UserInterface ui;
        const char* argv[] = {"server", "-p", "33333", nullptr};
        ui.parse(3, const_cast<char**>(argv));
        CHECK_EQUAL(false, ui.is_help_requested());
        CHECK_EQUAL(33333, ui.get_port());
    }

    // Тест 2.2
    TEST(Test_2_2) {
        UserInterface ui;
        const char* argv[] = {"server", "-p", "44444", nullptr};
        ui.parse(3, const_cast<char**>(argv));
        CHECK_EQUAL(44444, ui.get_port());
    }

    // Тест 2.3
    TEST(Test_2_3) {
        UserInterface ui;
        const char* argv[] = {"server", "-c", "my.conf", "-l", "my.log", "-p", "55555", nullptr};
        ui.parse(7, const_cast<char**>(argv));
        CHECK_EQUAL("my.conf", ui.get_config_path());
        CHECK_EQUAL("my.log", ui.get_log_path());
        CHECK_EQUAL(55555, ui.get_port());
    }

    // Тест 3.1
    TEST(Test_3_1) {
        UserInterface ui;
        const char* argv[] = {"server", "-x", nullptr};
        CHECK_THROW(ui.parse(2, const_cast<char**>(argv)), po::unknown_option);
    }

    // Тест 3.2
    TEST(Test_3_2) {
        UserInterface ui;
        const char* argv[] = {"server", "-p", nullptr};
        CHECK_THROW(ui.parse(2, const_cast<char**>(argv)), po::invalid_command_line_syntax);
    }
}
