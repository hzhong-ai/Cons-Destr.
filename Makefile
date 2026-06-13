test: a.o main.o
	g++ a.o main.o -o test
a.o: a.h a.cc
	g++ -c a.cc
main.o: main.cc a.h
	g++ -c main.cc
clean:
	rm *.o test
