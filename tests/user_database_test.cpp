#include <UnitTest++/UnitTest++.h>
#include <fstream>
#include <cstdio>
#include "../user_database.h"
#include "../logger.h"
#include "../errors.h"

struct DbFixture {
    Logger log;
    DbFixture() : log("test_db.log") {}
    ~DbFixture() {
        std::remove("test_users.conf");
        std::remove("test_db.log");
    }
    void write_db(const std::string& data) {
        std::ofstream f("test_users.conf");
        f << data;
    }
};

SUITE(UserDatabaseModule) {
    // Тест 1.1
    TEST_FIXTURE(DbFixture, Test_1_1_Db) {
        write_db("admin:pass123\nuser1:qwerty\n");
        UserDatabase db("test_users.conf", log);
        std::string p;
        CHECK(db.get_password("admin", p));
        CHECK_EQUAL("pass123", p);
    }

    // Тест 1.2
    TEST_FIXTURE(DbFixture, Test_1_2_Db) {
        write_db("test:test\n");
        UserDatabase db("test_users.conf", log);
        std::string p;
        CHECK(db.get_password("test", p));
    }

    // Тест 1.3
    TEST_FIXTURE(DbFixture, Test_1_3_Db) {
        write_db("");
        UserDatabase db("test_users.conf", log);
        std::string p;
        CHECK(!db.get_password("admin", p));
    }

    // Тест 1.4
    TEST_FIXTURE(DbFixture, Test_1_4_Db) {
        CHECK_THROW(UserDatabase db("notfound.conf", log), DatabaseError);
    }

    // Тест 1.5
    TEST_FIXTURE(DbFixture, Test_1_5_Db) {
        write_db("bad_string_without_colon\nadmin:pass123\n");
        UserDatabase db("test_users.conf", log);
        std::string p;
        CHECK(!db.get_password("bad_string_without_colon", p));
        CHECK(db.get_password("admin", p));
    }

    // Тест 2.1
    TEST_FIXTURE(DbFixture, Test_2_1_Db) {
        write_db("admin:pass123\n");
        UserDatabase db("test_users.conf", log);
        std::string p;
        CHECK(!db.get_password("unknown", p));
    }
}
