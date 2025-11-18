@echo off
echo 正在编译客户端UI测试程序...

g++ -static -static-libgcc -static-libstdc++ -I./include -I"C:/Program Files/OpenSSL-Win64/include" "C:/Program Files/OpenSSL-Win64/lib/VC/x64/MD/libcrypto_static.lib" -o client_ui_test.exe testA/client_ui_test.cpp src/client/ui/ClientUI.cpp src/common/log/LogManager.cpp src/common/utils/Utils.cpp -lws2_32 -liphlpapi

if %ERRORLEVEL% EQU 0 (
    echo 编译成功！生成的可执行文件：client_ui_test.exe
) else (
    echo 编译失败，请检查错误信息。
)

pause