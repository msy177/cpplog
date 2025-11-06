#include "../tool/tool.hpp"

#include <iostream>

int main()
{
    //test get_current_time
    const char* buf = Tool::get_current_time();
    std::cout<<buf<<std::endl;

    //test get_tid
    pid_t tid = Tool::get_tid();
    std::cout<<tid<<std::endl;
    return 0;
}