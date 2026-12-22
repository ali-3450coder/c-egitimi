# Makefile — ehttp (M19.4, final capstone). `make ci` is the local gate a CI
# server would run; `make test` unit-tests the parser AND drives the real server
# with real curl. [PLATFORM: GNU make; Linux/epoll; needs curl for integration]

CC       ?= gcc
CFLAGS   := -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -O2 -g

SRV_SRC  := server.c http.c conn.c
BIN      := ehttp
TEST_SRC := test_http.c http.c
TESTBIN  := test_http

.PHONY: all clean test verify asan analyze ci

all: $(BIN)

$(BIN): $(SRV_SRC)
	$(CC) $(CFLAGS) $(SRV_SRC) -o $@

$(TESTBIN): $(TEST_SRC)
	$(CC) $(CFLAGS) $(TEST_SRC) -o $@

test: $(TESTBIN) $(BIN)
	./$(TESTBIN)
	bash ./test_server.sh ./$(BIN)

verify:
	$(CC) $(CFLAGS) -fsyntax-only server.c http.c conn.c test_http.c

asan:
	$(CC) -std=c17 -Wall -Wextra -O1 -g -fsanitize=address,undefined \
		$(TEST_SRC) -o test_asan
	./test_asan
	$(CC) -std=c17 -Wall -Wextra -O1 -g -fsanitize=address,undefined \
		$(SRV_SRC) -o ehttp_asan
	bash ./test_server.sh ./ehttp_asan

analyze:
	@if $(CC) -std=c17 -fanalyzer -fsyntax-only -x c /dev/null >/dev/null 2>&1; then \
		for f in server.c http.c conn.c; do \
			echo "-- analyze $$f"; \
			$(CC) -std=c17 -fanalyzer -fsyntax-only $$f || exit 1; \
		done; \
	else \
		echo "analyze: skipped ($(CC) does not support -fanalyzer)"; \
	fi

ci: verify test asan analyze
	@echo "===== CI PASSED ====="

clean:
	$(RM) $(BIN) $(TESTBIN) test_asan ehttp_asan *.o
