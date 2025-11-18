#include "common/crypto/CryptoUtils.h"
#include <iostream>
#include <cassert>
#include <cstring>
#include <fstream>

int main() {
    // 重定向输出到log.txt文件
    std::ofstream logfile("log.txt");
    std::streambuf* orig_cout = std::cout.rdbuf();
    std::cout.rdbuf(logfile.rdbuf());
    
    std::cout << "Starting crypto test..." << std::endl;
    
    // Test crypto module
    CryptoUtils crypto;
    std::cout << "CryptoUtils created" << std::endl;
    
    const char* plaintext = "Hello, This is a test message for encryption!";
    char ciphertext[256];
    char decrypted[256];
    
    std::cout << "Original text: " << plaintext << std::endl;

    int encryptedLen = crypto.aesEncrypt(plaintext, strlen(plaintext), ciphertext, sizeof(ciphertext));
    std::cout << "Encryption completed, length: " << encryptedLen << std::endl;
    assert(encryptedLen > 0);

    int decryptedLen = crypto.aesDecrypt(ciphertext, encryptedLen, decrypted, sizeof(decrypted));
    std::cout << "Decryption completed, length: " << decryptedLen << std::endl;
    assert(decryptedLen > 0);

    decrypted[decryptedLen] = '\0'; // Add string terminator
    assert(strcmp(plaintext, decrypted) == 0); // Verify encryption/decryption correctness

    std::cout << "Decrypted text: " << decrypted << std::endl;
    std::cout << "Crypto test completed" << std::endl;
    
    // 恢复标准输出
    std::cout.rdbuf(orig_cout);
    std::cout << "Crypto test completed. Results saved to log.txt" << std::endl;
    
    return 0;
}