#include "../include/cpplog_logger.h"
#include "../include/cpplog_message.h"


#include <stdarg.h>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <cstring>
#include <iostream>
#include <sstream>

namespace cpplog{


       LogLogger::LogLogger(const std::string& log_logger_name
        ,const LogLevel& log_logger_level
        ,LogFormatter::Ptr formatter
        ,const std::vector<LogSink::Ptr>& log_logger_sinks
        )
        :log_logger_name_(log_logger_name)
        ,log_logger_level_(log_logger_level)
        ,log_formatter_(formatter)
        ,log_logger_sinks_(log_logger_sinks.begin(),log_logger_sinks.end()){
        } 

        LogLogger::~LogLogger() = default;

        void LogLogger::log(LogLevel level,const char* file_name,const char* function_name,size_t file_line,const char* fmt,va_list al){
                char* buf;
                std::string message;
                int len = vasprintf(&buf,fmt,al);
                if(len<0){
                        message = "格式化日志消息失败!";
                }
                else{
                        message.assign(buf,len);
                        free(buf);
                }
                LogMessage logfullmessage(log_logger_name_, log_logger_level_, file_name, function_name, file_line, message);
                std::stringstream ss;
                log_formatter_->format(ss,logfullmessage);
                log_really(std::move(ss.str()));
        }

          void LogLogger::debug(const char *file_name, const char *function_name, size_t file_line, const char *fmt, ...){
                if (log_logger_level_ > LogLevel::DEBUG){
                        return;
                }
                va_list ap;
                va_start(ap,fmt);
                log(LogLevel::DEBUG,file_name,function_name,file_line,fmt,ap);
                va_end(ap);
        }
           void LogLogger::info(const char *file_name, const char *function_name, size_t file_line, const char *fmt, ...){
                if (log_logger_level_ > LogLevel::INFO){
                        return;
                }
                va_list ap;
                va_start(ap,fmt);
                log(LogLevel::INFO,file_name,function_name,file_line,fmt,ap);
                va_end(ap);
        }
           void LogLogger::warn(const char *file_name, const char *function_name, size_t file_line, const char *fmt, ...){
                if (log_logger_level_ > LogLevel::WARN){
                        return;
                }
                va_list ap;
                va_start(ap,fmt);
                log(LogLevel::WARN,file_name,function_name,file_line,fmt,ap);
                va_end(ap);
        }
           void LogLogger::error(const char *file_name, const char *function_name, size_t file_line, const char *fmt, ...){
                if (log_logger_level_ > LogLevel::ERROR){
                        return;
                }
                va_list ap;
                va_start(ap,fmt);
                log(LogLevel::ERROR,file_name,function_name,file_line,fmt,ap);
                va_end(ap);
        }


        LogLoggerSync::LogLoggerSync(const std::string& log_logger_name
        ,const LogLevel& log_logger_level
        ,LogFormatter::Ptr formatter
        ,const std::vector<LogSink::Ptr>& log_logger_sinks
        )
        :LogLogger(log_logger_name,log_logger_level,formatter,log_logger_sinks){
                std::cout<<"同步日志器: "<<log_logger_name<<" 创建完成!"<<std::endl;
        }
        LogLoggerSync::~LogLoggerSync(){
        }

        void LogLoggerSync::log_really(const std::string& message){
                std::unique_lock<std::mutex> lock(log_logger_mutex_);
                if(log_logger_sinks_.empty()){return;}
                for(auto& it:log_logger_sinks_){
                        it->log(message.c_str(),message.size());
                }
        }

}