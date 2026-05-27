CC := aarch64-linux-gnu-gcc
#CC := gcc
CFLAGS :=-g -Wall -Wextra -O2 -I.
MODULES := IMU Interrupt RS422 Uart um982
# INCLUDES = -I./IMU -I./Interrupt -I.RS422 -I./Uart -I./um982
INCLUDES = $(addprefix -I./, $(MODULES))
SRCS := $(wildcard *.c) $(foreach dir, $(MODULES), $(wildcard $(dir)/*.c))
OBJS := $(SRCS:.c=.o)
TARGET := app_uart

.PHONY: all clean debug

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm
	# 构建成功后清除中间目标文件(.o)
	@rm -f $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

debug:
	$(MAKE) CFLAGS="$(CFLAGS) -g -O0 -DDEBUG" all
