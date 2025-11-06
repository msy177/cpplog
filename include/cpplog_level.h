#ifndef CPPLOG_LEVEL_H
#define CPPLOG_LEVEL_H


#include <string>

namespace cpplog{

enum class LogLevel{
    INFO,
    DEBUG,
    WARN,
    ERROR,
};

const char* get_level_string(LogLevel level);

}
#endif