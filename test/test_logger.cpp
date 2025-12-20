#include "../include/cpplog_logger.h"


#include <iostream>
#include <string.h>
#include <vector>

using namespace std;


int main(){


    //test logger


    //test01-- sync logger

    cpplog::LogSink::Ptr log_sink_console_ptr = cpplog::LogSinkFactory::get_log_sink_ptr<cpplog::LogSinkConsole>();
    cpplog::LogSink::Ptr log_sink_file_ptr = cpplog::LogSinkFactory::get_log_sink_ptr<cpplog::LogSinkFile>("one.txt");
    
    std::vector<cpplog::LogSink::Ptr> sinks;
    sinks.push_back(log_sink_console_ptr);
    sinks.push_back(log_sink_file_ptr);
    cpplog::LogFormatter::Ptr formatter(new cpplog::LogFormatter());
    cpplog::LogLoggerSync logger_sync("同步日志器",cpplog::LogLevel::DEBUG,formatter,sinks);
    int i = 1;
    while(i<=10)
    logger_sync.debug(__FILE__,__FUNCTION__,__LINE__,"hello i am a test message : %d",i++);
    // msy@msy-virtual-machine:~/Cpplog/test$ ./test_logger
    // 同步日志器: 同步日志器 创建完成!
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 1
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 2
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 3
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 4
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 5
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 6
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 7
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 8
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 9
    // [17:41:48][132916261139392][DEBUG][同步日志器][test_logger.cpp:main:29] hello i am a test message : 10
    // msy@msy-virtual-machine:~/Cpplog/test$
}