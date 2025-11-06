#include "cpplog_level.h"

#include <iostream>

using namespace cpplog;

int main()
{
    std::string level1 = get_level_string(LogLevel::INFO);
    std::string level2 = get_level_string(LogLevel::DEBUG);
    std::string level3 = get_level_string(LogLevel::WARN);
    std::string level4 = get_level_string(LogLevel::ERROR);
    std::cout<<level1<<std::endl;
    std::cout<<level2<<std::endl;
    std::cout<<level3<<std::endl;
    std::cout<<level4<<std::endl;
    return 0;
}