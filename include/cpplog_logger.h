#ifndef CPPLOG_LOGGER_H
#define CPPLOG_LOGGER_H


#include "cpplog_level.h"
#include "cpplog_sink.h"
#include "cpplog_format.h"


#include <string>
#include <mutex>
#include <vector>


namespace cpplog{

class LogLogger{
public:
    LogLogger(const std::string& log_logger_name
        ,const LogLevel& log_logger_level
        ,LogFormatter::Ptr formatter
        ,const std::vector<LogSink::Ptr>& log_logger_sinks
        );
    virtual ~LogLogger();

    void debug(const char* file_name,const char* function_name,size_t file_line,const char* fmt,...);
    void info(const char* file_name,const char* function_name,size_t file_line,const char* fmt,...);
    void warn(const char* file_name,const char* function_name,size_t file_line,const char* fmt,...);
    void error(const char* file_name,const char* function_name,size_t file_line,const char* fmt,...);

    void log(LogLevel level,const char* file_name,const char* function_name,size_t file_line,const char* fmt,va_list al);
    
    virtual void log_really(const std::string& message){}

protected:
    std::string log_logger_name_;                   //日志器名称
    LogLevel log_logger_level_;                     //日志器输出限制等级
    LogFormatter::Ptr log_formatter_;                    //日志格式化器
    std::vector<LogSink::Ptr> log_logger_sinks_;    //日志器落地方式
    std::mutex log_logger_mutex_;                   //log互斥锁

};


class LogLoggerSync : public LogLogger{
public:
    LogLoggerSync(const std::string& log_logger_name
        ,const LogLevel& log_logger_level
        ,LogFormatter::Ptr formatter
        ,const std::vector<LogSink::Ptr>& log_logger_sinks
        );
    ~LogLoggerSync();
private:
    void log_really(const std::string& message) override;
};


}

#endif