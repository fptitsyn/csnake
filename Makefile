main: main.c
	clang -lncurses -Wall -lm main.c -o main

clean: main
	rm -f main

debug: main.c
	clang -ggdb3 -O0 -lncurses -Wall -lm main.c -o debug
