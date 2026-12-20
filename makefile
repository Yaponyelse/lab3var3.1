.PHONY: all clean

all: lab3.exe

lab3.exe: main.o deque.o sorts.o
	gcc main.o deque.o sorts.o -o lab3.exe

main.o: main.c deque.h sorts.h
	gcc -c main.c -o main.o

deque.o: deque.c deque.h
	gcc -c deque.c -o deque.o

sorts.o: sorts.c sorts.h deque.h
	gcc -c sorts.c -o sorts.o

clean:
	del /Q /F main.o deque.o sorts.o lab3.exe 2>nul
