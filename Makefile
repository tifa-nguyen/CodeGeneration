CC = gcc
CFLAGS = -g -Wall -Wshadow
DEPS = token.h main.c parser.c parser.h scanner.c scanner.h testTree.c testTree.h buildTree.c buildTree.h
OBJ = main.o parser.o scanner.o testTree.o
EXEC = statSem
OUTPUTS = temp.txt, *.asm

%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c -o $@ $<

statSem: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

.PHONY: tar clean

tar:
	tar -cvf tiffany-nguyen-P4.tar *

clean:
	rm $(EXEC) $(OBJ) $(OUTPUTS)
