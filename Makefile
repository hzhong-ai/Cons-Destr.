test: a.o b.o main.o
	g++ a.o b.o main.o -o test
a.o: a.h a.cc
	g++ -c a.cc
b.o: b.h b.cc
	g++ -c b.cc
main.o: main.cc a.h b.h
	g++ -c main.cc
clean:
	rm *.o test
