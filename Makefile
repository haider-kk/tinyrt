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

sanitize:
	mkdir -p build
	for t in $(TESTS); do \
		n=`basename $$t .c`; \
		$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer \
		$(SRC) $$t -o build/$$n.san && ./build/$$n.san || exit 1; \
	done

coverage:
	mkdir -p build/cov
	cd build/cov && \
	$(CC) -std=c99 -I../../inc -O0 --coverage -c ../../src/*.c && \
	for t in ../../$(TESTS); do \
		n=`basename $$t .c`; \
		$(CC) -std=c99 -I../../inc -O0 --coverage $$t *.o -o $$n && ./$$n; \
	done
	cd build/cov && gcov *.gcda > /dev/null
	@echo "Coverage files generated in build/cov/"

misra:
	mkdir -p build
	cppcheck --addon=misra --enable=all --inline-suppr \
		--check-level=exhaustive \
		--suppress=missingIncludeSystem \
		--suppress=misra-c2012-21.6:src/platform.c \
		--suppress=unusedFunction:src/fsm.c \
		--suppress=unusedFunction:src/watchdog.c \
		--suppress=staticFunction:src/msg_queue.c \
		--suppress=staticFunction:src/ring_buffer.c \
		--suppress=misra-c2012-8.7:src/fsm.c \
		--suppress=misra-c2012-8.7:src/watchdog.c \
		-Iinc src 2> build/misra_report.txt
	@echo "MISRA report: build/misra_report.txt"

clean:
	rm -rf build