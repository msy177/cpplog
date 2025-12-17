#ifndef CPPLOG_MESSAGE_H
#define CPPLOG_MESSAGE_H


#include "cpplog_level.h"


#include <memory>
#include <thread>

namespace cpplog{
    
class LogMessage{
public:

    using Ptr = std::shared_ptr<LogMessage>;
    
    //时间跟线程id不需要传参
    LogMessage(const std::string& log_logger_name,
        LogLevel log_level,
        const std::string& log_file_name,
        const std::string& log_function_name,
        size_t log_file_line,
        const std::string& log_message);

    ~LogMessage();

public:
    std::string log_loggger_name_;      //日志器名称
    LogLevel log_level_;                //日志等级
    size_t log_time_;                   //日志打印时间
    std::thread::id log_thread_tid_;    //日志所属线程
    std::string log_file_name_;         //文件名
    std::string log_function_name_;     //函数名
    size_t log_file_line_;              //行号
    std::string log_message_;           //日志主体消息
};

}


#endif