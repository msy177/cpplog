#include "../include/cpplog_sink.h"
#include "../include/cpplog_logger.h"
#include <iostream>
#include <string.h>
#include <vector>
using namespace std;

int main(){


    //01-- test LogSinkConsole
    cpplog::LogSinkConsole log_sink_console;
    log_sink_console.log("hello,i am a test message-01\n",strlen("hello,i am a test message-01\n"));


    //02-- test LogSinkFile
    cpplog::LogSinkFile log_sink_file("one.txt");
    log_sink_file.log("hello,i am a test message-02\n",strlen("hello,i am a test message-02\n"));


    //03-- test LogSinkFactory
    cpplog::LogSink::Ptr log_sink_console_ptr = cpplog::LogSinkFactory::get_log_sink_ptr<cpplog::LogSinkConsole>();
    log_sink_console_ptr->log("hello,i am a test message-03\n",strlen("hello,i am a test message-03\n"));
    cpplog::LogSink::Ptr log_sink_file_ptr = cpplog::LogSinkFactory::get_log_sink_ptr<cpplog::LogSinkFile>("one.txt");
    log_sink_file_ptr->log("hello,i am a test message-04\n",strlen("hello,i am a test message-04\n"));

    std::vector<cpplog::LogSink::Ptr> sinks{log_sink_console_ptr};

    cpplog::LogLogger log_logger("test_logger",cpplog::LogLevel::DEBUG,"",sinks);
    log_logger.debug(__FILE__,__FUNCTION__,__LINE__,"test message,num :%d",10);
    

}