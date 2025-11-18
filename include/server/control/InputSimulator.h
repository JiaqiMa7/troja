#ifndef INPUT_SIMULATOR_H
#define INPUT_SIMULATOR_H

#include <windows.h>

/**
 * @brief 输入模拟类
 * 
 * 通过SendInput()函数模拟鼠标移动、点击和键盘输入
 */
class InputSimulator {
public:
    /**
     * @brief 构造函数
     */
    InputSimulator();

    /**
     * @brief 析构函数
     */
    ~InputSimulator();

    /**
     * @brief 模拟鼠标移动
     * @param x X坐标
     * @param y Y坐标
     * @return 操作成功返回true，否则返回false
     */
    bool moveMouse(int x, int y);

    /**
     * @brief 模拟鼠标左键点击
     * @return 操作成功返回true，否则返回false
     */
    bool leftMouseClick();

    /**
     * @brief 模拟鼠标右键点击
     * @return 操作成功返回true，否则返回false
     */
    bool rightMouseClick();

    /**
     * @brief 模拟键盘按键
     * @param keyCode 虚拟键码
     * @return 操作成功返回true，否则返回false
     */
    bool pressKey(WORD keyCode);

    /**
     * @brief 模拟键盘按键组合（按下）
     * @param keyCode 虚拟键码
     * @return 操作成功返回true，否则返回false
     */
    bool keyDown(WORD keyCode);

    /**
     * @brief 模拟键盘按键组合（释放）
     * @param keyCode 虚拟键码
     * @return 操作成功返回true，否则返回false
     */
    bool keyUp(WORD keyCode);

    /**
     * @brief 模拟文本输入
     * @param text 要输入的文本
     * @return 操作成功返回true，否则返回false
     */
    bool inputText(const char* text);
};

#endif // INPUT_SIMULATOR_H