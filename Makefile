CC = gcc
CFLAGS = -Wall -g -std=gnu99

TARGET = stage1exe
SRC = driver.c lexer.c parser.c
OBJS = $(SRC:.c=.o)
DEPS = lexer.h lexerDef.h parser.h parserDef.h

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
