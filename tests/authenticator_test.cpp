#include <UnitTest++/UnitTest++.h>
#include <fstream>
#include <cstdio>
#include "../authenticator.h"
#include "../user_database.h"
#include "../logger.h"

struct AuthFixture {
    Logger log;
    AuthFixture() : log("test_auth.log") {
        std::ofstream f("test_auth.conf");
        f << "admin:SupErP@$$w0rd\n";
    }
    ~AuthFixture() {
        std::remove("test_auth.conf");
        std::remove("test_auth.log");
    }
};

SUITE(AuthenticatorModule) {
    // Тест 1.1
    TEST_FIXTURE(AuthFixture, Test_1_1_Auth) {
        UserDatabase db("test_auth.conf", log);
        Authenticator auth(db, log);
        std::string salt = "4F9C429F5C6884DB";
        std::string hash = "9C67ABCFAD8E46E78F89173497800E5EE143D67C";
        CHECK(auth.authenticate("admin", salt, hash));
    }

    // Тест 1.2
    TEST_FIXTURE(AuthFixture, Test_1_2_Auth) {
        UserDatabase db("test_auth.conf", log);
        Authenticator auth(db, log);
        CHECK(!auth.authenticate("admin", "4F9C429F5C6884DB", "WRONGHASH000000000000000000000000000000"));
    }

    // Тест 1.3
    TEST_FIXTURE(AuthFixture, Test_1_3_Auth) {
        UserDatabase db("test_auth.conf", log);
        Authenticator auth(db, log);
        CHECK(!auth.authenticate("unknown", "4F9C429F5C6884DB", "9C67ABCFAD8E46E78F89173497800E5EE143D67C"));
    }

    // Тест 2.1
    TEST_FIXTURE(AuthFixture, Test_2_1_Auth) {
        UserDatabase db("test_auth.conf", log);
        Authenticator auth(db, log);
        std::string s1 = auth.generate_salt();
        std::string s2 = auth.generate_salt();
        CHECK_EQUAL(16, s1.length());
        CHECK(s1 != s2);
    }
}
