#ifndef TOOL_HPP
#define TOOL_HPP

#include <time.h>
#include <stdio.h>
#include <thread>
#include <unistd.h>
#include <sys/syscall.h>

#define TIME_BUF_SIZE 30

class Tool{
public:
    static const char* get_current_time()
    {
        thread_local char buf[TIME_BUF_SIZE];
        struct timespec ts;
        clock_gettime(CLOCK_REALTIME_COARSE,&ts);//faster get time
        struct tm tm;
        localtime_r(&ts.tv_sec,&tm);
        snprintf(buf, TIME_BUF_SIZE,
             "%04d-%02d-%02d %02d:%02d:%02d.%03ld",
             tm.tm_year + 1900,  // tm_year是自1900年的偏移
             tm.tm_mon + 1,      // tm_mon是0-11，需+1
             tm.tm_mday,
             tm.tm_hour,
             tm.tm_min,
             tm.tm_sec,
             ts.tv_nsec / 1000000);  // 纳秒→毫秒
        return buf;
    }
    static pid_t get_tid(){
        return static_cast<pid_t>(syscall(SYS_gettid));
    }
        
};

#endif