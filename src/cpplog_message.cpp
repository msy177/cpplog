#include "../include/cpplog_message.h"

namespace cpplog{
    LogMessage::LogMessage(const std::string& log_message,const LogLevel log_level)
    :log_message_(log_message)
    ,log_level_(log_level)
    {}
    LogMessage::~LogMessage(){}
}