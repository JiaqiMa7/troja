cmake_minimum_required(VERSION 3.15)
project(RemoteControl)

set(CMAKE_CXX_STANDARD 11)
set(OUTPUT_DIR ${CMAKE_SOURCE_DIR}/bin)

# 公共模块
add_library(common STATIC
    src/common/network/SocketManager.cpp
    src/common/crypto/CryptoUtils.cpp
    src/common/network/PacketParser.cpp
    src/common/log/LogManager.cpp
    src/common/utils/Utils.cpp
    src/common/system/AutoStartUtils.cpp
    src/common/system/SystemInfoUtils.cpp
    src/common/system/SystemService.cpp
)

# 远程控制模块（组员C负责）
add_library(remotecontrol STATIC
    src/server/control/ScreenCapturer.cpp
    src/server/control/InputSimulator.cpp
    src/server/control/RemoteController.cpp
    src/client/ui/ClientUI.cpp
)

# 服务端
add_executable(RemoteServer
    src/server/main_server.cpp
)

# 客户端
add_executable(RemoteClient
    src/client/main_client.cpp
)

# 测试程序
add_executable(screen_capture_test testB/screen_capture_test.cpp)
add_executable(input_simulator_test testB/input_simulator_test.cpp)
add_executable(remote_controller_test testB/remote_controller_test.cpp)
add_executable(client_ui_test testA/client_ui_test.cpp)

# 链接依赖库
target_link_libraries(common ws2_32 crypt32 advapi32 iphlpapi gdi32)
target_link_libraries(remotecontrol common)
target_link_libraries(RemoteServer remotecontrol common)
target_link_libraries(RemoteClient remotecontrol common)
target_link_libraries(screen_capture_test remotecontrol common)
target_link_libraries(input_simulator_test remotecontrol common)
target_link_libraries(remote_controller_test remotecontrol common)
target_link_libraries(client_ui_test common)

# 包含目录
target_include_directories(common PUBLIC include)
target_include_directories(remotecontrol PUBLIC include)
target_include_directories(RemoteServer PRIVATE include)
target_include_directories(RemoteClient PRIVATE include)
target_include_directories(screen_capture_test PRIVATE include)
target_include_directories(input_simulator_test PRIVATE include)
target_include_directories(remote_controller_test PRIVATE include)
target_include_directories(client_ui_test PRIVATE include)

# 设置输出目录
set_target_properties(RemoteServer RemoteClient screen_capture_test input_simulator_test remote_controller_test client_ui_test 
    PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR}
)

# 设置库输出目录
set_target_properties(common remotecontrol 
    PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${OUTPUT_DIR}
               ARCHIVE_OUTPUT_DIRECTORY ${OUTPUT_DIR}
)