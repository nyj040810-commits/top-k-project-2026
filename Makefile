CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -O2 -Isrc

SRC = src/topk.c src/fullSort.c src/minHeap.c src/quickSelect.c

.PHONY: all test run charts clean

all: test

tests/test_topk.out: tests/test_topk.c $(SRC) src/topk.h
	$(CC) $(CFLAGS) -o $@ tests/test_topk.c $(SRC)

src/main.out: src/main.c $(SRC) src/topk.h
	$(CC) $(CFLAGS) -o $@ src/main.c $(SRC)

test: tests/test_topk.out
	./tests/test_topk.out

run: src/main.out
	./src/main.out

charts: src/main.out
	python3 tools/plot.py

clean:
	rm -f src/*.out tests/*.out
