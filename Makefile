CC = gcc
CFLAGS = -Wall -pthread

my_allocator: main.o malloc.o free.o realloc.o globals.o
	$(CC) $(CFLAGS) -o my_allocator main.o malloc.o free.o realloc.o globals.o

main.o: main.c allocator.h
	$(CC) $(CFLAGS) -c main.c

malloc.o: malloc.c allocator.h
	$(CC) $(CFLAGS) -c malloc.c

free.o: free.c allocator.h
	$(CC) $(CFLAGS) -c free.c

realloc.o: realloc.c allocator.h
	$(CC) $(CFLAGS) -c realloc.c

globals.o: globals.c allocator.h
	$(CC) $(CFLAGS) -c globals.c

clean:
	rm -f *.o my_allocator