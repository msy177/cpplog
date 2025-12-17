#include "../include/cpplog_logger.h"
#include "../include/cpplog_message.h"


#include <stdarg.h>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <cstring>


namespace cpplog{


       LogLogger::LogLogger(const std::string& log_logger_name
        ,const LogLevel& log_logger_level
        ,const std::string log_logger_pattern
        ,const std::vector<LogSink::Ptr>& log_logger_sinks
        )
        :log_logger_name_(log_logger_name)
        ,log_logger_level_(log_logger_level)
        ,log_logger_pattern_(log_logger_pattern)
        ,log_logger_sinks_(log_logger_sinks){
        } 

        LogLogger::~LogLogger() = default;


        void LogLogger::debug(const char *file_name, const char *function_name, size_t file_line, const char *fmt, ...){
                if (log_logger_level_ > LogLevel::DEBUG){
                        return;
                }
                va_list ap;
                va_start(ap,fmt);

                char* buf;
                std::string message;
                int ret = vasprintf(&buf,fmt,ap);
                if(ret < 0){
                        message = "格式化日志消息失败!";
                }
                else{
                        message.assign(buf,ret);
                        free(buf);
                }
                LogMessage logfullmessage(log_logger_name_,log_logger_level_,file_name,function_name,file_line,message);
                // std::stringstream ss;
                        
        }
}