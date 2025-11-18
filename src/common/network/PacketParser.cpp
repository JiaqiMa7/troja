#include "common/network/PacketParser.h"
#include <cstring>

PacketParser::PacketParser() : dataLength(0), commandType(0) {
}

PacketParser::~PacketParser() {
}

bool PacketParser::parseHeader(const char* headerData) {
    if (headerData == nullptr) {
        return false;
    }
    
    // 前4字节为数据长度
    dataLength = *(int*)headerData;
    // 后4字节为命令类型
    commandType = *(int*)(headerData + 4);
    
    return true;
}

int PacketParser::packHeader(char* buffer, int dataLen, int cmdType) {
    if (buffer == nullptr) {
        return 0;
    }
    
    // 前4字节为数据长度
    *(int*)buffer = dataLen;
    // 后4字节为命令类型
    *(int*)(buffer + 4) = cmdType;
    
    return 8; // 头部固定为8字节
}

int PacketParser::getDataLength() const {
    return dataLength;
}

int PacketParser::getCommandType() const {
    return commandType;
}

void PacketParser::setDataLength(int len) {
    dataLength = len;
}

void PacketParser::setCommandType(int type) {
    commandType = type;
}