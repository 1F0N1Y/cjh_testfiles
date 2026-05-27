CC := aarch64-linux-gnu-gcc
# CC := gcc
CFLAGS := -Wall -Wextra -O2 -I.
CFLAGS_DEBUG := -Wall -Wextra -g -O0 -I. -DDEBUG
SRCS := $(wildcard *.c)
OBJS := $(SRCS:.c=.o)
TARGET := app_flexray
TARGET_DEBUG := app_flexray.debug

.PHONY: all clean debug release run-gdb

# 默认构建优化版本
all: release

# 优化版本（删除.o文件）
release: CFLAGS := -Wall -Wextra -O2 -I.
release: clean
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

# 调试版本（保留调试信息）
debug: CFLAGS := -Wall -Wextra -g -O0 -I. -DDEBUG
debug: clean
	$(CC) $(CFLAGS) -o $(TARGET_DEBUG) $(SRCS)
	@echo "调试版本构建完成，使用命令: gdb $(TARGET_DEBUG)"

# 运行gdb调试
run-gdb: debug
	gdb $(TARGET_DEBUG)

# 清理所有文件
clean:
	rm -f $(OBJS) $(TARGET) $(TARGET_DEBUG) *.out core