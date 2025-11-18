#include "server/control/InputSimulator.h"
#include <cstring>

InputSimulator::InputSimulator() {
    // 构造函数中暂时不需要特殊初始化
}

InputSimulator::~InputSimulator() {
    // 析构函数中暂时不需要特殊清理
}

bool InputSimulator::moveMouse(int x, int y) {
    // 准备鼠标输入事件
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dx = (x * 65536) / GetSystemMetrics(SM_CXSCREEN);
    input.mi.dy = (y * 65536) / GetSystemMetrics(SM_CYSCREEN);
    input.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_MOVE;
    
    // 发送输入事件
    return SendInput(1, &input, sizeof(INPUT)) == 1;
}

bool InputSimulator::leftMouseClick() {
    // 准备鼠标左键按下事件
    INPUT input[2] = {0};
    
    // 按下鼠标左键
    input[0].type = INPUT_MOUSE;
    input[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    
    // 释放鼠标左键
    input[1].type = INPUT_MOUSE;
    input[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
    
    // 发送输入事件
    return SendInput(2, input, sizeof(INPUT)) == 2;
}

bool InputSimulator::rightMouseClick() {
    // 准备鼠标右键按下和释放事件
    INPUT input[2] = {0};
    
    // 按下鼠标右键
    input[0].type = INPUT_MOUSE;
    input[0].mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;
    
    // 释放鼠标右键
    input[1].type = INPUT_MOUSE;
    input[1].mi.dwFlags = MOUSEEVENTF_RIGHTUP;
    
    // 发送输入事件
    return SendInput(2, input, sizeof(INPUT)) == 2;
}

bool InputSimulator::pressKey(WORD keyCode) {
    // 准备键盘按下和释放事件
    INPUT input[2] = {0};
    
    // 按下键
    input[0].type = INPUT_KEYBOARD;
    input[0].ki.wVk = keyCode;
    
    // 释放键
    input[1].type = INPUT_KEYBOARD;
    input[1].ki.wVk = keyCode;
    input[1].ki.dwFlags = KEYEVENTF_KEYUP;
    
    // 发送输入事件
    return SendInput(2, input, sizeof(INPUT)) == 2;
}

bool InputSimulator::keyDown(WORD keyCode) {
    // 准备键盘按下事件
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = keyCode;
    
    // 发送输入事件
    return SendInput(1, &input, sizeof(INPUT)) == 1;
}

bool InputSimulator::keyUp(WORD keyCode) {
    // 准备键盘释放事件
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = keyCode;
    input.ki.dwFlags = KEYEVENTF_KEYUP;
    
    // 发送输入事件
    return SendInput(1, &input, sizeof(INPUT)) == 1;
}

bool InputSimulator::inputText(const char* text) {
    size_t len = strlen(text);
    if (len == 0) return true;
    
    // 为每个字符创建输入事件
    INPUT* inputs = new INPUT[len * 2];
    ZeroMemory(inputs, sizeof(INPUT) * len * 2);
    
    for (size_t i = 0; i < len; i++) {
        // 按下字符键
        inputs[i * 2].type = INPUT_KEYBOARD;
        inputs[i * 2].ki.wVk = VkKeyScan(text[i]);
        
        // 释放字符键
        inputs[i * 2 + 1].type = INPUT_KEYBOARD;
        inputs[i * 2 + 1].ki.wVk = VkKeyScan(text[i]);
        inputs[i * 2 + 1].ki.dwFlags = KEYEVENTF_KEYUP;
    }
    
    // 发送所有输入事件
    UINT result = SendInput(len * 2, inputs, sizeof(INPUT));
    
    // 清理内存
    delete[] inputs;
    
    return result == len * 2;
}