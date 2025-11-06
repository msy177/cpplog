#include "cpplog_format.h"

namespace cpplog{

std::string Format::format_log(LogMessage &logmessage)
    {
        thread_local char buf[LOG_LENGTH];
        memset(buf, 0, sizeof(buf));

        snprintf(buf, sizeof(buf), "[%s][%d] %s %s\n",
                 Tool::get_current_time(),
                 Tool::get_tid(),
                 get_level_string(logmessage.level_),
                 logmessage.message_.c_str());
        return buf;
    }
    
}