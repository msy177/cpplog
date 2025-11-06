# 极简配置：编译工具+核心选项（-Wall查警告，-g调试，-I指定include路径）
CC := g++
CFLAGS := -Wall -g -I../include -I ../tool  # 确保能找到 ../include 头文件
LDFLAGS := -lpthread  # 日志库常用线程库，不需要可直接删除

# 自动找源文件：test目录所有.cc + src目录所有.cc
TEST_SRC := $(wildcard *.cc)
SRC_SRC := $(wildcard ../src/*.cc)

# 自动生成目标程序名（test目录的.cc文件→同名可执行）
TARGETS := $(patsubst %.cc,%,$(TEST_SRC))

# 默认目标：编译所有测试程序
all: $(TARGETS)

# 编译规则：每个测试程序 = 自身.cc + 所有src目录的.cc
%: %.cc $(SRC_SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# 清理规则：删除所有可执行文件
clean:
	rm -f $(TARGETS)

.PHONY: all clean