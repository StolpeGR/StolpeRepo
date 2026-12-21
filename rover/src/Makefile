CFLAGS = -O3 -Wall -Wextra -Werror -pedantic

rover: rover.o recurse.o memoize.o dp.o
	gcc -O3 -o rover rover.o recurse.o memoize.o dp.o

rover.o: rover.c
	gcc $(CFLAGS) -c rover.c

recurse.o: recurse.c 
	gcc $(CFLAGS) -c recurse.c

memoize.o: memoize.c
	gcc $(CFLAGS) -c memoize.c

dp.o: dp.c
	gcc $(CFLAGS) -c dp.c
