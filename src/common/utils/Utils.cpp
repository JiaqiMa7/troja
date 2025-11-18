#include "common/utils/Utils.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <filesystem>

Utils::Utils() {
}

Utils::~Utils() {
}

std::vector<std::string> Utils::split(const std::string& str, const std::string& delimiter) {
    std::vector<std::string> tokens;
    if (str.empty()) {
        return tokens;
    }

    std::string::size_type pos = 0;
    std::string::size_type delimiterPos = str.find(delimiter, pos);

    while (delimiterPos != std::string::npos) {
        tokens.push_back(str.substr(pos, delimiterPos - pos));
        pos = delimiterPos + delimiter.length();
        delimiterPos = str.find(delimiter, pos);
    }

    // 添加最后一个token
    tokens.push_back(str.substr(pos));
    return tokens;
}

std::string Utils::trim(const std::string& str) {
    if (str.empty()) {
        return str;
    }

    std::string::size_type first = str.find_first_not_of(' ');
    if (first == std::string::npos) {
        return "";
    }

    std::string::size_type last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

std::string Utils::toUpperCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

std::string Utils::toLowerCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

bool Utils::fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

long Utils::getFileSize(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file) {
        return -1;
    }
    return static_cast<long>(file.tellg());
}