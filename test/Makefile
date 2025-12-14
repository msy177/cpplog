# 强制指定shell，避免环境差异
SHELL := /bin/bash
# 编译工具和参数
CXX := g++
CXXFLAGS := -std=c++11 -Wall -g -O2 -I../include
# 核心路径
CORE_SRC_DIR := ../src
# 自动查找文件
CORE_SRCS := $(wildcard $(CORE_SRC_DIR)/*.cpp)
TEST_SRCS := $(wildcard *.cpp)
# 生成目标文件
CORE_OBJS := $(CORE_SRCS:.cpp=.o)
TEST_OBJS := $(TEST_SRCS:.cpp=.o)
# 生成程序名（每个test cpp对应一个程序）
TARGETS := $(TEST_SRCS:.cpp=)

# 默认目标：编译所有测试程序
.PHONY: all clean
all: $(TARGETS)

# 关键规则：每个测试程序 = 测试o + 核心o
%: %.o $(CORE_OBJS)
    $(CXX) $(CXXFLAGS) -o $@ $^

# 编译o文件（核心+测试通用）
%.o: %.cpp
    $(CXX) $(CXXFLAGS) -c $< -o $@

# 清理所有产物
clean:
    rm -rf $(CORE_OBJS) $(TEST_OBJS) $(TARGETS)