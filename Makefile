test: a.o main.o
	gcc a.o main.o -o test
a.o: a.h a.cc
	gcc -c a.cc
main.o: main.cc a.h
	gcc -c main.cc
