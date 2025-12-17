#include "../include/cpplog_message.h"
#include "../include/util.hpp"

namespace cpplog{


      LogMessage::LogMessage(const std::string& log_logger_name,
        LogLevel log_level,
        const std::string& log_file_name,
        const std::string& log_function_name,
        size_t log_file_line,
        const std::string& log_message)
        :log_loggger_name_(log_logger_name)
        ,log_level_(log_level)
        ,log_time_(util::now())
        ,log_thread_tid_(std::this_thread::get_id())
        ,log_file_name_(log_file_name)
        ,log_function_name_(log_function_name)
        ,log_file_line_(log_file_line)
        ,log_message_(std::move(log_message)){
        }

        LogMessage::~LogMessage(){
        }

        

}