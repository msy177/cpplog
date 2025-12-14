# 1. 配置项：根据项目修改
CC = g++                          # 编译器（C++ 用 g++，C 用 gcc）
CFLAGS = -std=c++11 -Wall -g -O2      # 编译选项：C++11 标准、显示警告、生成调试信息
INCLUDES = -I./include            # 头文件搜索目录（关联 include 文件夹）
TARGET = cpplog                   # 最终生成的可执行程序名
TEST_TARGET = test_cpplog         # 测试程序名

# 2. 自动查找源文件
SRC_DIR = ./src
TEST_DIR = ./test
# 查找 src 下所有 .cpp 文件
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
# 查找 test 下所有 .cpp 文件
TEST_SRCS = $(wildcard $(TEST_DIR)/*.cpp)

# 3. 生成目标文件（.o）列表
OBJS = $(SRCS:.cpp=.o)
TEST_OBJS = $(TEST_SRCS:.cpp=.o)


# 4. 默认目标：编译主程序
all: $(TARGET)

# 5. 编译主程序：链接目标文件
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 6. 编译源文件为目标文件（.cpp → .o）
%.o: %.cpp
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@


# 7. 编译测试程序：链接主程序目标文件 + 测试文件
test: $(TEST_TARGET)

$(TEST_TARGET): $(OBJS) $(TEST_OBJS)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^


# 8. 清理编译产物
clean:
	rm -f $(SRC_DIR)/*.o $(TEST_DIR)/*.o $(TARGET) $(TEST_TARGET)


# 伪目标（避免与同名文件冲突）
.PHONY: all test clean