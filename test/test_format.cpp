#include "../include/cpplog_format.h"


#include <iostream>
#include <ostream>
#include <sstream>
#include <string>


using namespace std;


int main(){


    //test format


    //test01-- default format
    // cpplog::LogFormatter format;
    // stringstream ss;

    // cpplog::LogMessage logfullmessage("测试日志器",
    // cpplog::LogLevel::DEBUG,
    // __FILE__,
    // __FUNCTION__,
    // __LINE__,
    // "i am a test message for format");
    // format.format(ss,logfullmessage);

    // cout<<ss.str();
    // msy@msy-virtual-machine:~/Cpplog/test$ ./test_format 
    // [16:57:51][136227735331776][DEBUG][测试日志器][test_format.cpp:main:24] i am a test message for format


    //test02-- custom format
    // cpplog::LogFormatter format("%m+1%n");
    // stringstream ss;

    // cpplog::LogMessage logfullmessage("测试日志器",
    // cpplog::LogLevel::DEBUG,
    // __FILE__,
    // __FUNCTION__,
    // __LINE__,
    // "i am a test message for format");
    // format.format(ss,logfullmessage);

    // cout<<ss.str();
    // // msy@msy-virtual-machine:~/Cpplog/test$ ./test_format 
    // // i am a test message for format+1
    // // msy@msy-virtual-machine:~/Cpplog/test$ 

    

}