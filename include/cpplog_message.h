#ifndef CPPLOG_MESSAGE_H
#define CPPLOG_MESSAGE_H

#include <string>
#include <thread>

#include "cpplog_level.h"

namespace cpplog{

class LogMessage{
public:
    LogMessage(
        LogLevel level,
        const std::string &file_name,
        const std::string &function_name,
        const int &line,
        const std::string &message);
    ~LogMessage();
    //时间、线程Id、级别、文件名、函数名、行号、日志消息体、换行符
    std::string time_;
    pid_t thread_id_;
    LogLevel level_;
    std::string file_name_;
    std::string function_name_;
    uint64_t line_;
    std::string message_;
};

}


#endif
