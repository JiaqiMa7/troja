#include "common/network/SocketManager.h"
#include "common/network/PacketParser.h"
#include "common/crypto/CryptoUtils.h"
#include "common/log/LogManager.h"
#include "common/utils/Utils.h"
#include <iostream>
#include <cassert>
#include <string>

int main() {
    std::cout << "开始测试公共基础模块..." << std::endl;

    // 测试日志模块
    std::cout << "1. 测试日志模块..." << std::endl;
    LogManager logger("test.log", LogManager::LOG_DEBUG);
    logger.info("日志模块测试开始");
    logger.debug("这是一条调试信息");
    logger.warning("这是一条警告信息");
    logger.error("这是一条错误信息");
    std::cout << "日志模块测试完成" << std::endl;

    // 测试加密模块
    std::cout << "2. 测试加密模块..." << std::endl;
    CryptoUtils crypto;
    const char* plaintext = "Hello, This is a test message for encryption!";
    char ciphertext[256];
    char decrypted[256];

    int encryptedLen = crypto.aesEncrypt(plaintext, strlen(plaintext), ciphertext, sizeof(ciphertext));
    assert(encryptedLen > 0);

    int decryptedLen = crypto.aesDecrypt(ciphertext, encryptedLen, decrypted, sizeof(decrypted));
    assert(decryptedLen > 0);

    decrypted[decryptedLen] = '\0'; // 添加字符串结束符
    assert(strcmp(plaintext, decrypted) == 0); // 验证加解密正确性

    std::cout << "原始文本: " << plaintext << std::endl;
    std::cout << "解密文本: " << decrypted << std::endl;
    std::cout << "加密模块测试完成" << std::endl;

    // 测试工具模块
    std::cout << "3. 测试工具模块..." << std::endl;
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

    std::cout << "工具模块测试完成" << std::endl;

    // 测试协议解析模块
    std::cout << "4. 测试协议解析模块..." << std::endl;
    PacketParser parser;
    char header[8];
    int packedLen = parser.packHeader(header, 1024, 1);
    assert(packedLen == 8);

    bool parsed = parser.parseHeader(header);
    assert(parsed);
    assert(parser.getDataLength() == 1024);
    assert(parser.getCommandType() == 1);

    std::cout << "协议解析模块测试完成" << std::endl;

    // 网络模块需要在实际网络环境中测试，这里只做基本实例化测试
    std::cout << "5. 测试网络模块..." << std::endl;
    SocketManager socketMgr;
    std::cout << "网络模块实例化成功" << std::endl;

    std::cout << "所有模块测试完成!" << std::endl;
    return 0;
}