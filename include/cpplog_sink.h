
//先把大体框架搞定 后续再解决一些数据写入失败时候的边界问题 TODO....




#ifndef CPPLOG_SINK_H
#define CPPLOG_SINK_H


#include <iostream>
#include <fstream>
#include <string>
#include <memory>
#include <utility>
#include <type_traits>

namespace cpplog{


class LogSink{
public:
    using Ptr = std::shared_ptr<LogSink>;
    virtual ~LogSink();
    virtual void log(const char* data,size_t len);
};


class LogSinkConsole : public LogSink{
public:
    using Ptr = std::shared_ptr<LogSinkConsole>;
    void log(const char* data,size_t len) override;
    ~LogSinkConsole() override;
};


class LogSinkFile : public LogSink{
public:
    using Ptr = std::shared_ptr<LogSinkFile>;
    LogSinkFile(const std::string& log_sink_file_name);
    void log(const char* data,size_t len) override;
    ~LogSinkFile()override;
private:
    std::ofstream ofs_;
    std::string log_sink_file_name_;
};


class LogSinkFactory{
public:
    template<class T,class... Args>
    static LogSink::Ptr get_log_sink_ptr(Args&&... args){
        // static_assert(std::is_base_of_v<LogSink,T>::value,"T must inherit from LogSink"); //编译器检查继承关系
        return std::make_shared<T>(std::forward<Args>(args)...);
    }
};


}


#endif