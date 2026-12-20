.PHONY: all clean

all: lab3.exe

lab3.exe: main.o deque.o sorts.o files.o benchmark.o
	gcc main.o deque.o sorts.o files.o benchmark.o -o lab3.exe

main.o: main.c deque.h sorts.h files.h benchmark.h
	gcc -c main.c -o main.o

deque.o: deque.c deque.h
	gcc -c deque.c -o deque.o

sorts.o: sorts.c sorts.h deque.h
	gcc -c sorts.c -o sorts.o

files.o: files.c files.h deque.h
	gcc -c files.c -o files.o

benchmark.o: benchmark.c benchmark.h deque.h sorts.h files.h
	gcc -c benchmark.c -o benchmark.o
clean:
	rm -f main.o deque.o sorts.o files.o benchmark.o lab3.exe