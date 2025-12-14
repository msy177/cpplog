#ifndef CPPLOG_MESSAGE_H
#define CPPLOG_MESSAGE_H


#include "cpplog_level.h"

namespace cpplog{
    
class LogMessage{
public:
    LogMessage(const std::string& log_message,const LogLevel log_level);
    ~LogMessage();
private:
    std::string log_message_; //日志主体消息
    LogLevel log_level_; //日志等级
};

}


#endif