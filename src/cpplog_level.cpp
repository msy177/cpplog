#include "../include/cpplog_level.h"

namespace cpplog{

      const char* get_log_level(LogLevel& log_level){
        switch(log_level){
            case LogLevel::DEBUG:
                return "DEBUG";
            case LogLevel::INFO:
                return "INFO";
            case LogLevel::WARN:
                return "WARN";
            case LogLevel::ERROR:
                return "ERROR";
            default:
                return "UNKNOW";
        }
        return "UNKNOW";
    } 
    
}