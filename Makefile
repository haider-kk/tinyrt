CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Wconversion -Werror -Iinc -g
SRC = $(filter-out src/main.c, $(wildcard src/*.c))
TESTS = $(wildcard tests/test_*.c)

all:
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) src/main.c -o build/tinyrt

test:
	mkdir -p build
	for t in $(TESTS); do \
		n=`basename $$t .c`; \
		$(CC) $(CFLAGS) $(SRC) $$t -o build/$$n && ./build/$$n || exit 1; \
	done

misra:
	mkdir -p build
	cppcheck --addon=misra --enable=all --inline-suppr \
		--suppress=missingIncludeSystem \
		--suppress=unusedFunction \
		--suppress=staticFunction \
		--suppress=misra-c2012-8.7:src/ring_buffer.c \
		-Iinc src 2> build/misra_report.txt
	@echo "MISRA report: build/misra_report.txt"

clean:
	rm -rf build