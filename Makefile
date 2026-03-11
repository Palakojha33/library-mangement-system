all:
	gcc -o library main.c library.c

clean:
	rm -f library *.o
