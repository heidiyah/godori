godori: main.o godori.o
	gcc main.o godori.o -o godori

main.o: main.c godori.h
	gcc -c main.c

godori.o: godori.c godori.h
	gcc -c godori.c

clean:
	rm -f *.o godori