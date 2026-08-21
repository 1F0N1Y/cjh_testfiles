CC ?= gcc
CFLAGS = -Wall -Wextra -O2
TARGET = charge

OBJS = main.o charge.o gasgauge.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lrt

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJS)
