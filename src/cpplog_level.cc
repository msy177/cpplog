#include "cpplog_level.h"

namespace cpplog{

const char* get_level_string(LogLevel level){
    switch(level){
        case LogLevel::INFO:return "INFO";
        case LogLevel::DEBUG:return "DEBUG";
        case LogLevel::WARN:return "WARN";
        case LogLevel::ERROR:return "ERROR";
        default: return "UNKNOWN";
    }
} 
}