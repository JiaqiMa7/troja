#include "common/system/AutoStartUtils.h"
#include <shlobj.h>
#include <cstring>

AutoStartUtils::AutoStartUtils(LogManager& logInst) : log(logInst) {
}

AutoStartUtils::~AutoStartUtils() {
}

bool AutoStartUtils::getStartupPath(char* path, int maxLen) {
    // 调用SHGetFolderPath获取公共启动文件夹
    if (SHGetFolderPathA(NULL, CSIDL_COMMON_STARTUP, NULL, 0, path) != S_OK) {
        log.error("获取启动文件夹失败");
        return false;
    }
    
    // 拼接完整的文件路径
    strcat_s(path, maxLen, "\\svghost.exe");
    return true;
}

bool AutoStartUtils::copyToStartup() {
    char selfPath[MAX_PATH] = {0};
    char startupPath[MAX_PATH] = {0};

    // 获取自身路径
    if (GetModuleFileNameA(NULL, selfPath, MAX_PATH) == 0) {
        log.error("获取程序路径失败");
        return false;
    }
    
    // 获取启动文件夹路径
    if (!getStartupPath(startupPath, MAX_PATH)) {
        return false;
    }
    
    // 复制文件（覆盖已存在文件）
    if (!CopyFileA(selfPath, startupPath, FALSE)) {
        log.error("复制到启动文件夹失败，错误码：%d", GetLastError());
        return false;
    }
    
    log.info("程序已复制到启动文件夹：%s", startupPath);
    return true;
}

bool AutoStartUtils::setRegAutoStart(const char* keyName, const char* exePath) {
    char regPath[] = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
    HKEY hKey;
    
    // 打开注册表项
    LONG ret = RegOpenKeyExA(HKEY_LOCAL_MACHINE, regPath, 0, KEY_ALL_ACCESS, &hKey);
    if (ret != ERROR_SUCCESS) {
        log.error("打开注册表失败，错误码：%d", ret);
        return false;
    }
    
    // 设置注册表值
    ret = RegSetValueExA(hKey, keyName, 0, REG_EXPAND_SZ, (BYTE*)exePath, strlen(exePath) + 1);
    if (ret != ERROR_SUCCESS) {
        log.error("设置注册表失败，错误码：%d", ret);
        RegCloseKey(hKey);
        return false;
    }
    
    RegCloseKey(hKey);
    log.info("注册表自启动已配置，键名：%s", keyName);
    return true;
}

bool AutoStartUtils::removeRegAutoStart(const char* keyName) {
    char regPath[] = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
    HKEY hKey;
    
    LONG ret = RegOpenKeyExA(HKEY_LOCAL_MACHINE, regPath, 0, KEY_ALL_ACCESS, &hKey);
    if (ret != ERROR_SUCCESS) {
        log.error("打开注册表失败，错误码：%d", ret);
        return false;
    }
    
    ret = RegDeleteValueA(hKey, keyName);
    RegCloseKey(hKey);
    
    if (ret != ERROR_SUCCESS) {
        log.error("删除注册表项失败，错误码：%d", ret);
        return false;
    }
    
    log.info("已移除注册表自启动项：%s", keyName);
    return true;
}