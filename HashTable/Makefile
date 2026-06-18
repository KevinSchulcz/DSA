CC = gcc
CFLAGS = 

SRC = src/main.c src/hashTable.c src/prime.c

default: compile run clean

compile: $(SRC)
	$(CC) $(CFLAGS) -o ht_test $(SRC)

run:
	./ht_test

.PHONEY: clean
clean:
	rm ht_test