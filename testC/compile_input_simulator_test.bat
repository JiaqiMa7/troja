@echo off
echo 正在编译输入模拟测试程序...

g++ -static -static-libgcc -static-libstdc++ -I./include -I"C:/Program Files/OpenSSL-Win64/include" "C:/Program Files/OpenSSL-Win64/lib/VC/x64/MD/libcrypto_static.lib" -o input_simulator_test.exe testB/input_simulator_test.cpp src/server/control/InputSimulator.cpp src/common/log/LogManager.cpp src/common/utils/Utils.cpp -lws2_32 -liphlpapi -lgdi32

if %ERRORLEVEL% EQU 0 (
    echo 编译成功！生成的可执行文件：input_simulator_test.exe
) else (
    echo 编译失败，请检查错误信息。
)

pause