#ifndef CRYPTO_UTILS_H
#define CRYPTO_UTILS_H

#define AES_KEY_LENGTH 16

/**
 * @brief 加密工具类
 * 
 * 提供基于OpenSSL的AES加密和解密功能
 */
class CryptoUtils {
private:
    unsigned char aesKey[AES_KEY_LENGTH];  // AES密钥

public:
    /**
     * @brief 构造函数
     */
    CryptoUtils();

    /**
     * @brief 析构函数
     */
    ~CryptoUtils();

    /**
     * @brief AES加密
     * @param input 待加密数据
     * @param inputLen 待加密数据长度
     * @param output 加密后数据缓冲区
     * @param maxOutputLen 输出缓冲区最大长度
     * @return 加密后数据的实际长度，失败返回-1
     */
    int aesEncrypt(const char* input, int inputLen, char* output, int maxOutputLen);

    /**
     * @brief AES解密
     * @param input 待解密数据
     * @param inputLen 待解密数据长度
     * @param output 解密后数据缓冲区
     * @param maxOutputLen 输出缓冲区最大长度
     * @return 解密后数据的实际长度，失败返回-1
     */
    int aesDecrypt(const char* input, int inputLen, char* output, int maxOutputLen);

    /**
     * @brief 设置AES密钥
     * @param key 密钥数据
     * @param keyLen 密钥长度
     * @return 设置成功返回true，否则返回false
     */
    bool setAesKey(const unsigned char* key, int keyLen);
};

#endif // CRYPTO_UTILS_H