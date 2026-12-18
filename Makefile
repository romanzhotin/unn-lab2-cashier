CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = unn-lab2
SRCS = $(wildcard *.c)

all:
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) receipt.txt