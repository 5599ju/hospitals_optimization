CC=gcc
CFLAGS=-Wall -ansi
LDFLAGS=-lm
OBJ=preparsing.o main.o

preparsing: $(OBJ)
	$(CC) -o preparsing $(OBJ) $(LDFLAGS)

main.o: main.c preparsing.h
	$(CC) -c main.c $(CFLAGS)

preparsing.o: preparsing.c preparsing.h
	$(CC) -c preparsing.c $(CFLAGS)

clean: 
	rm -f *.o
	rm -f *~
	rm -f preparsing