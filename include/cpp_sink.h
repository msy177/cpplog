#ifndef CPP_SINK_H
#define CPP_SINK_H

#include <iostream>
#include <thread>
#include <fstream>
#include <memory>

namespace cpplog{

class LogSink{
public:
    using Ptr = std::shared_ptr<LogSink>;
public:
    virtual void log(const char* message,size_t len) = 0;
    virtual ~LogSink(){}
};

class LogSinkConsole :public LogSink{
public:
    void log(const char* message,size_t len) override{
        std::cout.write(message,len);
    }
    ~LogSinkConsole(){}
};

class LogSinkFile :public LogSink{
public:
    LogSinkFile(const std::string& filepath){
        ofs_.open(filepath,std::ios::app);
        if(!ofs_.is_open()){
            std::cerr<<"日志初始化文件打开失败"<<std::endl;
            exit(1);
        }
    }
    void log(const char* message,size_t len)override{
        ofs_.write(message,len);
    }
    ~LogSinkFile(){
        ofs_.close();
    }
private:
    std::ofstream ofs_;
};

class LogSinkFactory{
public:
    template<class T,class ...Args>
    static LogSink::Ptr get_logsink(Args&&... args){
        static_assert(std::is_base_of_v<LogSink, T>, 
                      "T must be a subclass of LogSink");
        return std::make_shared<T>(std::forward<Args>(args)...);
    }
};
}

#endif