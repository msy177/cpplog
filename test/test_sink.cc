#include "cpp_sink.h"

#include <iostream>
#include <string.h>

using namespace cpplog;

int main()
{
    LogSink::Ptr console_sink = LogSinkFactory::get_logsink<LogSinkConsole>();
    console_sink->log("i am a test message",strlen("i am a test message"));
    return 0;
}