#ifndef PACKET_PARSER_H
#define PACKET_PARSER_H

/**
 * @brief 协议解析类
 * 
 * 负责解析和封装网络通信协议
 * 协议格式：头部(8字节) + 数据区
 * 头部格式：4字节数据长度 + 4字节命令类型
 */
class PacketParser {
private:
    int dataLength;    // 数据长度
    int commandType;   // 命令类型
    
public:
    /**
     * @brief 构造函数
     */
    PacketParser();
    
    /**
     * @brief 析构函数
     */
    ~PacketParser();
    
    /**
     * @brief 解析数据包头部
     * @param headerData 头部数据
     * @return 解析成功返回true，否则返回false
     */
    bool parseHeader(const char* headerData);
    
    /**
     * @brief 封装数据包头部
     * @param buffer 存储头部数据的缓冲区
     * @param dataLen 数据长度
     * @param cmdType 命令类型
     * @return 封装的字节数
     */
    int packHeader(char* buffer, int dataLen, int cmdType);
    
    /**
     * @brief 获取数据长度
     * @return 数据长度
     */
    int getDataLength() const;
    
    /**
     * @brief 获取命令类型
     * @return 命令类型
     */
    int getCommandType() const;
    
    /**
     * @brief 设置数据长度
     * @param len 数据长度
     */
    void setDataLength(int len);
    
    /**
     * @brief 设置命令类型
     * @param type 命令类型
     */
    void setCommandType(int type);
};

#endif // PACKET_PARSER_H