#include "cpplog_message.h"

namespace cpplog{

LogMessage::LogMessage(
        LogLevel level,
        const std::string& file_name,
        const std::string& function_name,
        const int& line,
        const std::string& message)
        :file_name_(file_name),
        level_(level),
        function_name_(function_name),
        line_(line),
        message_(message){
}
LogMessage::~LogMessage(){
}

}