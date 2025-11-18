@echo off
echo 正在编译远程控制器测试程序...

g++ -static -static-libgcc -static-libstdc++ -I./include -I"C:/Program Files/OpenSSL-Win64/include" "C:/Program Files/OpenSSL-Win64/lib/VC/x64/MD/libcrypto_static.lib" -o remote_controller_test.exe testB/remote_controller_test.cpp src/server/control/RemoteController.cpp src/server/control/ScreenCapturer.cpp src/server/control/InputSimulator.cpp src/common/network/SocketManager.cpp src/common/crypto/CryptoUtils.cpp src/common/network/PacketParser.cpp src/common/log/LogManager.cpp src/common/utils/Utils.cpp src/common/system/AutoStartUtils.cpp src/common/system/SystemInfoUtils.cpp src/common/system/SystemService.cpp -lws2_32 -liphlpapi -lgdi32

if %ERRORLEVEL% EQU 0 (
    echo 编译成功！生成的可执行文件：remote_controller_test.exe
) else (
    echo 编译失败，请检查错误信息。
)

pause