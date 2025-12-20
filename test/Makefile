# 编译器配置
CXX = g++
# 编译选项：开启警告、调试信息、指定C++标准（可根据项目调整，比如c++17）
CXXFLAGS = -Wall -g -std=c++11 -O2
# 头文件搜索路径（上级的include目录）
INCLUDES = -I../include

# 目标可执行程序名称
TARGET = test_logger

# 依赖的源文件：测试文件 + src目录的实现文件
SRCS = test_logger.cpp \
       ../src/cpplog_level.cpp \
       ../src/cpplog_message.cpp \
       ../src/cpplog_sink.cpp \
       ../src/cpplog_logger.cpp \
       ../src/cpplog_format.cpp

# 编译规则：生成可执行程序
$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $(SRCS)

# 清理规则：删除生成的可执行文件
clean:
	rm -f $(TARGET)