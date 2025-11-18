#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

/**
 * @brief 通用工具类
 * 
 * 提供各种常用的工具函数
 */
class Utils {
public:
    /**
     * @brief 构造函数
     */
    Utils();

    /**
     * @brief 析构函数
     */
    ~Utils();

    /**
     * @brief 字符串分割函数
     * @param str 待分割的字符串
     * @param delimiter 分隔符
     * @return 分割后的字符串向量
     */
    static std::vector<std::string> split(const std::string& str, const std::string& delimiter);

    /**
     * @brief 去除字符串两端的空白字符
     * @param str 待处理的字符串
     * @return 处理后的字符串
     */
    static std::string trim(const std::string& str);

    /**
     * @brief 字符串转大写
     * @param str 待处理的字符串
     * @return 处理后的字符串
     */
    static std::string toUpperCase(const std::string& str);

    /**
     * @brief 字符串转小写
     * @param str 待处理的字符串
     * @return 处理后的字符串
     */
    static std::string toLowerCase(const std::string& str);

    /**
     * @brief 检查文件是否存在
     * @param filename 文件名
     * @return 存在返回true，否则返回false
     */
    static bool fileExists(const std::string& filename);

    /**
     * @brief 获取文件大小
     * @param filename 文件名
     * @return 文件大小（字节），失败返回-1
     */
    static long getFileSize(const std::string& filename);
};

#endif // UTILS_H