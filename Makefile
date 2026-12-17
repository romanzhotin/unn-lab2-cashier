CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = unn-lab2
SRCS = main.c

all:
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) receipt.txt