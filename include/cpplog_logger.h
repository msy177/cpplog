#ifndef CPPLOG_LOGGER_H
#define CPPLOG_LOGGER_H


#include "cpplog_level.h"
#include "cpplog_sink.h"

#include <string>
#include <mutex>
#include <vector>


namespace cpplog{

class LogLogger{
public:
    LogLogger(const std::string& log_logger_name
        ,const LogLevel& log_logger_level
        ,const std::string log_logger_pattern
        ,const std::vector<LogSink::Ptr>& log_logger_sinks
        );
    virtual ~LogLogger();

    void debug(const char* file_name,const char* functional_name,int file_line,const char* fmt,...);
    void info(const char* file_name,const char* functional_name,int file_line,const char* fmt,...);
    void warn(const char* file_name,const char* functional_name,int file_line,const char* fmt,...);
    void error(const char* file_name,const char* functional_name,int file_line,const char* fmt,...);
    
private:
    std::string log_logger_name_;                   //日志器名称
    LogLevel log_logger_level_;                     //日志器输出限制等级
    std::string log_logger_pattern_;                //日志器格式化规则
    std::vector<LogSink::Ptr> log_logger_sinks_;    //日志器落地方式
    std::mutex log_logger_mutex_;                   //log互斥锁
    static constexpr size_t BUFFER_SIZE = 4096;    // 线程局部缓冲区大小
    static constexpr size_t TIME_BUF_SIZE = 32;    // 时间字符串缓冲区（足够存 "2025-10-11 [10:30:31.123]"）

};


}

#endif