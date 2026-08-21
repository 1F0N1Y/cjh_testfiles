CC ?= gcc
CFLAGS = -Wall -Wextra -O2 -I../charge
TARGET = thread_led

OBJS = thread_led.o thermal.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lpthread -lrt

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJS)
