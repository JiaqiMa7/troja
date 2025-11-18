#include "common/system/SystemInfoUtils.h"
#include <winsock2.h>
#include <iphlpapi.h>
#include <ws2tcpip.h>
#include <iostream>

SystemInfoUtils::SystemInfoUtils() {
    // 初始化Winsock
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
}

SystemInfoUtils::~SystemInfoUtils() {
    // 清理Winsock
    WSACleanup();
}

bool SystemInfoUtils::getHostname(char* hostname, int size) {
    if (gethostname(hostname, size) == 0) {
        return true;
    }
    return false;
}

bool SystemInfoUtils::getLocalIP(char* ipAddr, int size) {
    char hostname[256];
    if (!getHostname(hostname, sizeof(hostname))) {
        return false;
    }

    struct hostent* host_entry = gethostbyname(hostname);
    if (host_entry == nullptr) {
        return false;
    }

    struct in_addr addr;
    memcpy(&addr, host_entry->h_addr_list[0], sizeof(addr));
    strncpy_s(ipAddr, size, inet_ntoa(addr), _TRUNCATE);
    return true;
}

bool SystemInfoUtils::getUsername(char* username, int size) {
    DWORD usernameLen = size;
    if (GetUserNameA(username, &usernameLen)) {
        return true;
    }
    return false;
}

std::string SystemInfoUtils::getOSVersion() {
    OSVERSIONINFOEX osvi;
    ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
    osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

    if (GetVersionEx((OSVERSIONINFO*)&osvi)) {
        std::string version = "Windows ";
        if (osvi.dwMajorVersion == 10 && osvi.dwMinorVersion == 0) {
            version += (osvi.wProductType == VER_NT_WORKSTATION) ? "10" : "Server 2016";
        } else if (osvi.dwMajorVersion == 6 && osvi.dwMinorVersion == 3) {
            version += (osvi.wProductType == VER_NT_WORKSTATION) ? "8.1" : "Server 2012 R2";
        } else if (osvi.dwMajorVersion == 6 && osvi.dwMinorVersion == 2) {
            version += (osvi.wProductType == VER_NT_WORKSTATION) ? "8" : "Server 2012";
        } else if (osvi.dwMajorVersion == 6 && osvi.dwMinorVersion == 1) {
            version += (osvi.wProductType == VER_NT_WORKSTATION) ? "7" : "Server 2008 R2";
        } else {
            version += std::to_string(osvi.dwMajorVersion) + "." + std::to_string(osvi.dwMinorVersion);
        }
        return version;
    }

    return "Unknown Windows Version";
}