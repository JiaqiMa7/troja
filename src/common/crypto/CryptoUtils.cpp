#include "common/crypto/CryptoUtils.h"
#include <openssl/aes.h>
#include <cstring>
#include <cstdlib>

CryptoUtils::CryptoUtils() {
    // 默认密钥
    const unsigned char defaultKey[AES_KEY_LENGTH] = {
        0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF,
        0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10
    };
    memcpy(aesKey, defaultKey, AES_KEY_LENGTH);
}

CryptoUtils::~CryptoUtils() {
}

int CryptoUtils::aesEncrypt(const char* input, int inputLen, char* output, int maxOutputLen) {
    if (!input || !output || inputLen <= 0) {
        return -1;
    }

    // 计算需要的输出缓冲区大小（考虑填充）
    int blockSize = AES_BLOCK_SIZE;
    int paddedLen = ((inputLen / blockSize) + 1) * blockSize;
    
    if (maxOutputLen < paddedLen) {
        return -1;
    }

    // 初始化AES密钥
    AES_KEY aesKeyEnc;
    AES_set_encrypt_key(aesKey, AES_KEY_LENGTH * 8, &aesKeyEnc);
    
    // 生成随机IV（初始化向量）
    unsigned char iv[AES_BLOCK_SIZE];
    for (int i = 0; i < AES_BLOCK_SIZE; i++) {
        iv[i] = rand() % 256;
    }
    
    // 将IV复制到输出缓冲区的开头
    memcpy(output, iv, AES_BLOCK_SIZE);
    
    // 执行AES-CBC加密
    AES_cbc_encrypt((const unsigned char*)input, 
                    (unsigned char*)output + AES_BLOCK_SIZE, 
                    inputLen, 
                    &aesKeyEnc, 
                    iv, 
                    AES_ENCRYPT);
    
    return paddedLen + AES_BLOCK_SIZE; // 返回IV + 加密数据的总长度
}

int CryptoUtils::aesDecrypt(const char* input, int inputLen, char* output, int maxOutputLen) {
    if (!input || !output || inputLen <= AES_BLOCK_SIZE || maxOutputLen < (inputLen - AES_BLOCK_SIZE)) {
        return -1;
    }

    // 初始化AES密钥
    AES_KEY aesKeyDec;
    AES_set_decrypt_key(aesKey, AES_KEY_LENGTH * 8, &aesKeyDec);
    
    // 从输入数据中提取IV
    unsigned char iv[AES_BLOCK_SIZE];
    memcpy(iv, input, AES_BLOCK_SIZE);
    
    // 执行AES-CBC解密
    AES_cbc_encrypt((const unsigned char*)input + AES_BLOCK_SIZE, 
                    (unsigned char*)output, 
                    inputLen - AES_BLOCK_SIZE, 
                    &aesKeyDec, 
                    iv, 
                    AES_DECRYPT);
    
    return inputLen - AES_BLOCK_SIZE;
}

bool CryptoUtils::setAesKey(const unsigned char* key, int keyLen) {
    if (!key || keyLen != AES_KEY_LENGTH) {
        return false;
    }

    memcpy(aesKey, key, AES_KEY_LENGTH);
    return true;
}