CC = gcc
TARGET = normal_web_server
CFLAGS = -Wall -Werror -g -O0

SOURCES = normal_web_server.c
INCLUDES =	-I.

OBJS = $(SOURCES:.c=.o)
DEPS = $(SOURCES:.c=.d)

%.o : %.c
	$(CC) -c $< $(CFLAGS) $(INCLUDES) -o $@

%.d : %.c
	$(CC) -MM $< $(CFLAGS) $(INCLUDES) -o $@

.PHONY: all
all: $(TARGET)

$(TARGET):  $(OBJS) $(DEPS)
	$(CC) $(CFLAGS) -o $(TARGET) $(TARGET).c

.PHONY: clean
clean:
	rm -f $(TARGET) *.o *.d