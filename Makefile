CC = gcc
CFLAGS = -Wall -g
LDFLAGS = -pthread -lrt

all: lab4

lab4: main.o bounded_buffer.o
	$(CC) $(CFLAGS) -o lab4 main.o bounded_buffer.o $(LDFLAGS)

main.o: main.c bounded_buffer.h
	$(CC) $(CFLAGS) -c main.c

bounded_buffer.o: bounded_buffer.c bounded_buffer.h
	$(CC) $(CFLAGS) -c bounded_buffer.c

clean:
	rm -f *.o lab4
