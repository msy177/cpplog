#ifndef CPPLOG_FORMAT_H
#define CPPLOG_FORMAT_H

#include "cpplog_message.h"
#include "tool.hpp"

#include <string.h>

#define LOG_LENGTH 256

namespace cpplog{

class Format{
public:
    static std::string format_log(LogMessage& logmessage);
    
};


}


#endif