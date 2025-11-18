#include "common/log/LogManager.h"
#include <iostream>

int main() {
    std::cout << "Starting log test..." << std::endl;
    
    // Test log module
    LogManager logger("log_test.log", LogManager::LOG_DEBUG);
    std::cout << "Logger created" << std::endl;
    
    logger.info("Log test started");
    std::cout << "Info message logged" << std::endl;
    
    logger.debug("This is a debug message");
    std::cout << "Debug message logged" << std::endl;
    
    logger.warning("This is a warning message");
    std::cout << "Warning message logged" << std::endl;
    
    logger.error("This is an error message");
    std::cout << "Error message logged" << std::endl;
    
    std::cout << "Log test completed" << std::endl;
    return 0;
}