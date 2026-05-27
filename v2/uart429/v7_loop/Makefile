#CC := aarch64-linux-gnu-gcc
CC := gcc
CFLAGS := -Wall -Wextra -O2 -I.
SRCS := $(wildcard *.c)
OBJS := $(SRCS:.c=.o)
TARGET := app_arinc429

.PHONY: all clean debug

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^
	# 构建成功后清除中间目标文件(.o)
	@rm -f $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

debug:
	$(MAKE) CFLAGS="$(CFLAGS) -g -O0 -DDEBUG" all
