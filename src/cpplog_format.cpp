#include "cpplog_format.h"


#include <iostream>
#include <tuple>
#include <cassert>


namespace cpplog{


    //基类
    LogFormat::~LogFormat(){
    }


    //主体消息格式化
    LogFormatMsg::LogFormatMsg(const std::string& str){
    }
    void LogFormatMsg::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<logfullmessage.log_message_;
    }


    //日志级别格式化
    LogFormatLevel::LogFormatLevel(const std::string& str){
    }
    void LogFormatLevel::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<get_log_level(logfullmessage.log_level_);
    }


    //日志器名称格式化
    LogFormatLoggerName::LogFormatLoggerName(const std::string& str){
    }
    void LogFormatLoggerName::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<logfullmessage.log_loggger_name_;
    }


    //线程ID格式化
    LogFormatThread::LogFormatThread(const std::string& str){
    }
    void LogFormatThread::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<logfullmessage.log_thread_tid_;
    }



    //时间格式化
    LogFormatTime::LogFormatTime(const std::string& str)
    :format_(str){
        if(format_.empty())
            format_ = "%H:%M:%S";
    }
    void LogFormatTime::format(std::ostream& os,const LogMessage& logfullmessage){
        time_t t = logfullmessage.log_time_;
        struct tm lt;
        localtime_r(&t,&lt);
        char tmp[128];
        strftime(tmp,127,format_.c_str(),&lt);
        os<<tmp;
    }


    //文件名格式化
    LogFormatFileName::LogFormatFileName(const std::string& str){
    }
    void LogFormatFileName::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<logfullmessage.log_file_name_;
    }


    //函数名格式化
    LogFormatFunction::LogFormatFunction(const std::string& str){
    }
    void LogFormatFunction::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<logfullmessage.log_function_name_;
    }


    //行号格式化
    LogFormatFileLine::LogFormatFileLine(const std::string& str){
    }
    void LogFormatFileLine::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<logfullmessage.log_file_line_;
    }


    //制表符格式化
    LogFormatTab::LogFormatTab(const std::string& str){
    }
    void LogFormatTab::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<"\t";
    }


    //换行符格式化
    LogFormatNewLine::LogFormatNewLine(const std::string& str){
    }
    void LogFormatNewLine::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<"\n";
    }


    //换行符格式化
    LogFormatOther::LogFormatOther(const std::string& str)
    :str_(str){
    }
    void LogFormatOther::format(std::ostream& os,const LogMessage& logfullmessage){
        os<<str_;
    }


    //
    LogFormatter::LogFormatter(const std::string& pattern)
    :pattern_(pattern){
        assert(parse_pattern());
    }

    
    const std::string LogFormatter::pattern(){
        return pattern_;
    }


    std::ostream& LogFormatter::format(std::ostream& os,const LogMessage& logfullmessage){
        for(auto& it:items_){
            it->format(os,logfullmessage);
        }
        return os;
    }




    LogFormat::Ptr LogFormatter::get_item(const std::string& fc,const std::string& subfmt){
        if (fc == "m") return LogFormat::Ptr(new LogFormatMsg(subfmt));
        if (fc == "p") return LogFormat::Ptr(new LogFormatLevel(subfmt));
        if (fc == "c") return LogFormat::Ptr(new LogFormatLoggerName(subfmt));
        if (fc == "t") return LogFormat::Ptr(new LogFormatThread(subfmt));
        if (fc == "d") return LogFormat::Ptr(new LogFormatTime(subfmt));
        if (fc == "f") return LogFormat::Ptr(new LogFormatFileName(subfmt));
        if (fc == "h") return LogFormat::Ptr(new LogFormatFunction(subfmt));
        if (fc == "l") return LogFormat::Ptr(new LogFormatFileLine(subfmt));
        if (fc == "T") return LogFormat::Ptr(new LogFormatTab(subfmt));
        if (fc == "n") return LogFormat::Ptr(new LogFormatNewLine(subfmt));
        return LogFormat::Ptr();
    }


    bool LogFormatter::parse_pattern() {
    // 默认格式 "%d{%H:%M:%S}%T%t%T[%p]%T[%c]%T%f:%l:%h%T%m%n" （新增%h函数名）
    std::vector<std::tuple<std::string, std::string, int>> arry;
    std::string format_key;    // 存放%后的格式化字符
    std::string format_val;    // 存放格式化字符后边 {} 中的子格式字符串
    std::string string_row;    // 存放原始的非格式化字符
    bool sub_format_error = false;
    size_t pos = 0;

    while (pos < pattern_.size()) {
        // 处理普通字符（非%）
        if (pattern_[pos] != '%') {
            string_row.append(1, pattern_[pos++]);
            continue;
        }

        // 处理转义的%%（两个%）
        if (pos + 1 < pattern_.size() && pattern_[pos + 1] == '%') {
            string_row.append(1, '%');
            pos += 2;
            continue;
        }

        // 普通字符缓冲区有内容，先存入数组
        if (!string_row.empty()) {
            arry.emplace_back(string_row, "", 0);
            string_row.clear();
        }

        // 当前位置是%，移动到格式化字符位置
        pos += 1;
        // 检查格式化字符是否有效（字母）
        if (pos >= pattern_.size() || !isalpha(pattern_[pos])) {
            std::cerr << "格式化错误：位置 " << pos - 1 << " 附近的%后不是有效字母！" << std::endl;
            return false;
        }

        // 提取格式化字符（如d、p、h等）
        format_key = pattern_[pos];
        pos += 1;

        // 处理子格式（{}包裹的内容）
        if (pos < pattern_.size() && pattern_[pos] == '{') {
            sub_format_error = true;
            pos += 1; // 跳过{
            // 读取直到}
            while (pos < pattern_.size()) {
                if (pattern_[pos] == '}') {
                    sub_format_error = false;
                    pos += 1; // 跳过}
                    break;
                }
                format_val.push_back(pattern_[pos++]);
            }
            // 检查是否有未闭合的{
            if (sub_format_error) {
                std::cerr << "格式化错误：子格式{}未闭合！" << std::endl;
                return false;
            }
        }

        // 存入格式化项
        arry.emplace_back(format_key, format_val, 1);
        format_key.clear();
        format_val.clear();
    }

    // 处理剩余的普通字符
    if (!string_row.empty()) {
        arry.emplace_back(string_row, "", 0);
    }

    // 构建格式化项列表
    for (const auto& it : arry) {
        const auto& key = std::get<0>(it);
        const auto& val = std::get<1>(it);
        int type = std::get<2>(it);

        if (type == 0) {
            // 普通字符项
            items_.push_back(std::make_shared<LogFormatOther>(key));
        } else {
            // 格式化项：调用新的get_item函数
            LogFormat::Ptr fi = get_item(key, val);
            if (!fi) {
                std::cerr << "不支持的格式化字符：%" << key << std::endl;
                return false;
            }
            items_.push_back(fi);
        }
    }

    return true;
}

    









}