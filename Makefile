# A Simple Example Makefile for soshell

CC=cc
CFLAGS=-c -Wall
LIBS=-lm
OBS= main.o execute.o parse.o socp.o redirects.o calc.o jpeg.o threads.o files.o fileutils.o recursos.o


all : soshell

main.o : shell.h main.c
	$(CC) $(CFLAGS) main.c

execute.o : shell.h execute.c
	$(CC) $(CFLAGS) execute.c

parse.o : shell.h parse.c
	$(CC) $(CFLAGS) parse.c

socp.o : shell.h socp.c
	$(CC) $(CFLAGS) socp.c

calc.o: calc.c shell.h
	$(CC) $(CFLAGS) calc.c

jpeg.o: jpeg.c shell.h
	$(CC) $(CFLAGS) jpeg.c

threads.o: threads.c threads.h
	$(CC) $(CFLAGS) threads.c

redirects.o: redirects.c shell.h
	$(CC) $(CFLAGS) redirects.c

files.o: files.c shell.h
	$(CC) $(CFLAGS) files.c

soshell : $(OBS)
	$(CC) -o soshell $(OBS) $(LIBS) -pthread

fileutils.o: fileutils.c shell.h
	$(CC) $(CFLAGS) fileutils.c

clean limpar:
	rm -f soshell *.o
	rm -f *~
	echo "Remover: Ficheiros executáveis, objetos e temporários."
