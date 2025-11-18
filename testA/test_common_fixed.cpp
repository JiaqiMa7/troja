#include "common/network/SocketManager.h"
#include "common/network/PacketParser.h"
#include "common/crypto/CryptoUtils.h"
#include "common/log/LogManager.h"
#include "common/utils/Utils.h"
#include <iostream>
#include <cassert>
#include <string>

int main() {
    std::cout << "Starting common module tests..." << std::endl;

    // Test log module
    std::cout << "1. Testing log module..." << std::endl;
    LogManager logger("test.log", LogManager::LOG_DEBUG);
    logger.info("Log module test started");
    logger.debug("This is a debug message");
    logger.warning("This is a warning message");
    logger.error("This is an error message");
    std::cout << "Log module test completed" << std::endl;

    // Test crypto module
    std::cout << "2. Testing crypto module..." << std::endl;
    CryptoUtils crypto;
    const char* plaintext = "Hello, This is a test message for encryption!";
    char ciphertext[256];
    char decrypted[256];

    int encryptedLen = crypto.aesEncrypt(plaintext, strlen(plaintext), ciphertext, sizeof(ciphertext));
    assert(encryptedLen > 0);

    int decryptedLen = crypto.aesDecrypt(ciphertext, encryptedLen, decrypted, sizeof(decrypted));
    assert(decryptedLen > 0);

    decrypted[decryptedLen] = '\0'; // Add string terminator
    assert(strcmp(plaintext, decrypted) == 0); // Verify encryption/decryption correctness

    std::cout << "Original text: " << plaintext << std::endl;
    std::cout << "Decrypted text: " << decrypted << std::endl;
    std::cout << "Crypto module test completed" << std::endl;

    // Test utility module
    std::cout << "3. Testing utility module..." << std::endl;
    std::string testStr = "  Hello, World!  ";
    std::string trimmed = Utils::trim(testStr);
    assert(trimmed == "Hello, World!");

    std::string upper = Utils::toUpperCase(testStr);
    assert(upper == "  HELLO, WORLD!  ");

    std::string lower = Utils::toLowerCase(testStr);
    assert(lower == "  hello, world!  ");

    std::string splitStr = "a,b,c,d";
    std::vector<std::string> tokens = Utils::split(splitStr, ",");
    assert(tokens.size() == 4);
    assert(tokens[0] == "a" && tokens[1] == "b" && tokens[2] == "c" && tokens[3] == "d");

    std::cout << "Utility module test completed" << std::endl;

    // Test packet parser module
    std::cout << "4. Testing packet parser module..." << std::endl;
    PacketParser parser;
    char header[8];
    int packedLen = parser.packHeader(header, 1024, 1);
    assert(packedLen == 8);

    bool parsed = parser.parseHeader(header);
    assert(parsed);
    assert(parser.getDataLength() == 1024);
    assert(parser.getCommandType() == 1);

    std::cout << "Packet parser module test completed" << std::endl;

    // Network module needs to be tested in actual network environment, here we just do basic instantiation test
    std::cout << "5. Testing network module..." << std::endl;
    SocketManager socketMgr;
    std::cout << "Network module instantiated successfully" << std::endl;

    std::cout << "All module tests completed!" << std::endl;
    return 0;
}