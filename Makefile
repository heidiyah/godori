godori: main.o godori.o card.o
	gcc main.o godori.o card.o -o godori

main.o: main.c godori.h card.h
	gcc -c main.c

godori.o: godori.c card.c godori.h card.h
	gcc -c godori.c

card.o: card.c card.h
	gcc -c card.c

clean:
	rm -f *.o godori