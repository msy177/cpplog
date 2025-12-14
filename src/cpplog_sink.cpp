#include "../include/cpplog_sink.h"




namespace cpplog{
    
    
    LogSink:: ~LogSink() = default;
    void LogSink:: log(const char* data,size_t len){}


    void LogSinkConsole:: log(const char* data,size_t len){
        std::cout.write(data,len);
    }
    LogSinkConsole:: ~LogSinkConsole(){}


    LogSinkFile:: LogSinkFile(const std::string& log_sink_file_name)
    :log_sink_file_name_(log_sink_file_name)
    {
        ofs_.open(log_sink_file_name_,std::ios::out | std::ios::app);
        if(!ofs_.is_open()){
            std::cerr<<"LogSinkFile():: open file fail!"<<std::endl;
            exit(-1);
        }
    }
    void LogSinkFile:: log(const char* data,size_t len){
        ofs_.write(data,len);
    }
    LogSinkFile:: ~LogSinkFile(){
        ofs_.close();
    }

}