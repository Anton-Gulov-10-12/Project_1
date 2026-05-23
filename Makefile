CC     = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = rle
OBJS   = main.o rle.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

main.o: main.c rle.h
	$(CC) $(CFLAGS) -c main.c

rle.o: rle.c rle.h
	$(CC) $(CFLAGS) -c rle.c

clean:
	rm -f $(OBJS) $(TARGET)
