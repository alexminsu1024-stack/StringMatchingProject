CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Isrc

SRC = src/naive.c src/kmp.c src/rabin_karp.c

.PHONY: all run test bench clean

all: matching

matching: src/main.c $(SRC) src/matching.h
	$(CC) $(CFLAGS) src/main.c $(SRC) -o matching

test_matching: tests/test_matching.c $(SRC) src/matching.h
	$(CC) $(CFLAGS) tests/test_matching.c $(SRC) -o test_matching

benchmark: experiments/benchmark.c $(SRC) src/matching.h
	$(CC) $(CFLAGS) experiments/benchmark.c $(SRC) -o benchmark

run: matching
	./matching

test: test_matching
	./test_matching

bench: benchmark
	./benchmark

clean:
	rm -f matching test_matching benchmark
