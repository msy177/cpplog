#ifndef CPPLOG_FORMAT_H
#define CPPLOG_FORMAT_H


#include "cpplog_message.h"


#include <memory>
#include <vector>

namespace cpplog{


//日志格式化基类
class LogFormat{

public:

    using Ptr = std::shared_ptr<LogFormat>;
    
    virtual ~LogFormat();

    virtual void format(std::ostream& os,const LogMessage& logfullmessage) = 0;

};

//主体消息格式化
class LogFormatMsg : public LogFormat{

public:

    LogFormatMsg(const std::string& str = "");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

};

//日志等级格式化
class LogFormatLevel : public LogFormat{

public:

    LogFormatLevel(const std::string& str= "");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

};

//日志器名称格式化
class LogFormatLoggerName : public LogFormat{

public:

     LogFormatLoggerName(const std::string& str = "");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

};

//线程ID格式化
class LogFormatThread : public LogFormat{

public:

     LogFormatThread(const std::string& str = "");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

};

//日志时间格式化
class LogFormatTime : public LogFormat{

public:

     LogFormatTime(const std::string& str = "%H:%M:%S");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

private:
    std::string format_;
};

//文件名格式化
class LogFormatFileName : public LogFormat{

public:

     LogFormatFileName(const std::string& str = "");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

};

//函数名格式化
class LogFormatFunction : public LogFormat{

public:

     LogFormatFunction(const std::string& str = "");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

};

//行号格式化
class LogFormatFileLine : public LogFormat{

public:

     LogFormatFileLine(const std::string& str = "");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

};

//制表符格式化
class LogFormatTab : public LogFormat{

public:

     LogFormatTab(const std::string& str = "");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

};

//换行符格式化
class LogFormatNewLine : public LogFormat{

public:

     LogFormatNewLine(const std::string& str = "");

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

};


class LogFormatOther : public LogFormat{

public:

    LogFormatOther(const std::string& str);

    void format(std::ostream& os,const LogMessage& logfullmessage) override;

private:
    std::string str_;
};


/*++++++++++*/

// %d 日期
// %T 制表符
// %t 线程id
// %p 日志级别
// %c 日志器名称
// %f 文件名
// %h 函数名
// %l 行号
// %m 主体消息
// %n 换行

//{年-月-日 时:分:秒} tab 线程ID tab [日志级别] tab [日志器名称] tab 文件名:函数名:行号 tab 主体消息 换行

class LogFormatter{

public:

    using Ptr = std::shared_ptr<LogFormatter>;

    LogFormatter(const std::string& pattern = "[%d{%H:%M:%S}][%t][%p][%c][%f:%h:%l] %m%n");

    const std::string pattern();

    std::ostream& format(std::ostream& os,const LogMessage& logfullmessage);

    LogFormat::Ptr get_item(const std::string& fc,const std::string& subfmt);

    bool parse_pattern();

private:

    std::string pattern_;
    std::vector<LogFormat::Ptr> items_;

};



}


#endif