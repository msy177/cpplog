#include "../include/cpplog_logger.h"

#include <stdarg.h>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <cstring>

namespace cpplog{


       LogLogger::LogLogger(const std::string& log_logger_name
        ,const LogLevel& log_logger_level
        ,const std::string log_logger_pattern
        ,const std::vector<LogSink::Ptr>& log_logger_sinks
        )
        :log_logger_name_(log_logger_name)
        ,log_logger_level_(log_logger_level)
        ,log_logger_pattern_(log_logger_pattern)
        ,log_logger_sinks_(log_logger_sinks)
        {} 
        LogLogger::~LogLogger() = default;

        // 2025-10-11 [10:30:31] DEBUG test.cc:main():18 [i am a test message]

        void LogLogger::debug(const char *file_name, const char *functional_name, int file_line, const char *fmt, ...)
        {
                if (log_logger_level_ > LogLevel::DEBUG){
                        return;
                }
                // 1. 处理可变参数，生成原始日志消息（复用线程局部缓冲区）
                va_list args;
                 va_start(args, fmt);
                thread_local char buffer[BUFFER_SIZE]; // 线程独有，复用，无锁
                // 原始消息写入缓冲区后半段（前半段留给时间/级别等拼接）
                const char *msg_start = buffer + TIME_BUF_SIZE + 64; // 预留足够空间给固定部分
                const size_t msg_buf_size = BUFFER_SIZE - (msg_start - buffer);
                int msg_len = vsnprintf((char*)msg_start, msg_buf_size, fmt, args);
                va_end(args);
                // 2. 高性能获取毫秒级时间（Linux 原生调用）
                char time_buf[TIME_BUF_SIZE];
                struct timespec ts;
                clock_gettime(CLOCK_REALTIME_COARSE, &ts); // 比 CLOCK_REALTIME 快 10 倍+
                struct tm tm;
                localtime_r(&ts.tv_sec, &tm); // 线程安全，无锁
                // 格式化时间：YYYY-MM-DD [HH:MM:SS.xxx]（带毫秒）
                int time_len = snprintf(time_buf, TIME_BUF_SIZE,
                                        "%04d-%02d-%02d [%02d:%02d:%02d.%03ld]",
                                        tm.tm_year + 1900,     // 年份：自1900年偏移 → 实际年份
                                        tm.tm_mon + 1,         // 月份：0-11 → 1-12
                                        tm.tm_mday,            // 日期
                                        tm.tm_hour,            // 小时
                                        tm.tm_min,             // 分钟
                                        tm.tm_sec,             // 秒
                                        ts.tv_nsec / 1000000); // 纳秒 → 毫秒

                // 3. 拼接完整日志（直接写入 thread_local buffer 开头，无中间拷贝）
                const char *level_str = get_log_level(log_logger_level_);
                int total_len = snprintf(buffer, BUFFER_SIZE,
                                         "%s %s [%s:%s():%d] %.*s\n",
                                         time_buf,        // 时间部分
                                         level_str,       // 日志级别
                                         file_name,       // 文件名
                                         functional_name, // 函数名
                                         file_line,       // 行号
                                         msg_len,         // 消息长度（避免二次 strlen）
                                         msg_start);      // 原始日志消息

                // 4. 写入所有日志 sink（高性能：直接传 char*+长度）

        }
}