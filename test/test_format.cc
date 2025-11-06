#include "cpplog_format.h"
#include "cpplog_message.h"
#include "cpplog_level.h"

#include <iostream>

using namespace cpplog;
int main()
{

    Format format;

    LogMessage message(LogLevel::INFO,__FILE__,__FUNCTION__,__LINE__,"I am a test message");
    
    std::cout<<Format::format_log(message);
    

    return 0;
}