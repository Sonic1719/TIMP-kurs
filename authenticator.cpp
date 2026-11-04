#include "authenticator.h"
#include <sstream>
#include <iomanip>
#include <cryptopp/osrng.h>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/filters.h>

Authenticator::Authenticator(UserDatabase& db_ref, Logger& log_ref) : db(db_ref), logger(log_ref) {}

std::string Authenticator::generate_salt() {
    CryptoPP::AutoSeededRandomPool prng;
    uint64_t raw_salt = 0;
    prng.GenerateBlock(reinterpret_cast<CryptoPP::byte*>(&raw_salt), sizeof(raw_salt));
    
    std::stringstream ss;
    ss << std::hex << std::uppercase << std::setfill('0') << std::setw(16) << raw_salt;
    return ss.str();
}

bool Authenticator::user_exists(const std::string& login) {
    std::string dummy_password;
    return db.get_password(login, dummy_password);
}

bool Authenticator::authenticate(const std::string& login, const std::string& salt16, const std::string& client_hash) {
    std::string password;
    if (!db.get_password(login, password)) {
        return false;
    }
    
    std::string expected_hash;
    std::string raw_data = salt16 + password;
    
    CryptoPP::SHA1 sha1;
    CryptoPP::StringSource ss(raw_data, true,
        new CryptoPP::HashFilter(sha1,
            new CryptoPP::HexEncoder(new CryptoPP::StringSink(expected_hash), true) 
        )
    );
    
    return (expected_hash == client_hash);
}

