#ifndef CPPLOG_LEVEL_H
#define CPPLOG_LEVEL_H


#include <string>


namespace cpplog{

    enum class LogLevel{
        DEBUG,
        INFO,
        WARN,
        ERROR
    };
    const char* get_log_level(LogLevel& log_level);
}

#endif

