# Makefile — msh (M19.3a parser/exec + M19.3b job control). `make ci` runs the
# exact local gate a CI server would. The shell reuses memkit's arena (M19.1).
#
# Targets:
#   make            build the msh binary (default)
#   make test       parser + job-table unit tests, jobctl demo, shell integration
#   make verify     strict syntax gate (no artifacts)
#   make asan       tests under ASan+UBSan
#   make analyze    gcc -fanalyzer static analysis
#   make ci         verify -> test -> asan -> analyze
#   make clean      remove build artifacts
# [PLATFORM: GNU make; POSIX gcc]

CC       ?= gcc
CFLAGS   := -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -O2 -g
MEMKIT   := ../M19.1
INCLUDES := -I. -I$(MEMKIT)

SHELL_SRC := shell.c parser.c exec.c builtins.c jobs.c signals.c $(MEMKIT)/arena.c
BIN       := msh

PARSER_TEST_SRC := test_parser.c parser.c $(MEMKIT)/arena.c
JOBS_TEST_SRC   := test_jobs.c jobs.c
DEMO_SRC        := jobctl_demo.c

.PHONY: all clean test verify asan analyze ci

all: $(BIN)

$(BIN): $(SHELL_SRC)
	$(CC) $(CFLAGS) $(INCLUDES) $(SHELL_SRC) -o $@

test_parser: $(PARSER_TEST_SRC)
	$(CC) $(CFLAGS) $(INCLUDES) $(PARSER_TEST_SRC) -o $@

test_jobs: $(JOBS_TEST_SRC)
	$(CC) $(CFLAGS) $(INCLUDES) $(JOBS_TEST_SRC) -o $@

jobctl_demo: $(DEMO_SRC)
	$(CC) $(CFLAGS) $(INCLUDES) $(DEMO_SRC) -o $@

test: test_parser test_jobs jobctl_demo $(BIN)
	./test_parser
	./test_jobs
	./jobctl_demo
	bash ./test_shell.sh ./$(BIN)

verify:
	$(CC) $(CFLAGS) $(INCLUDES) -fsyntax-only \
		shell.c parser.c exec.c builtins.c jobs.c signals.c \
		test_parser.c test_jobs.c jobctl_demo.c

asan:
	$(CC) -std=c17 -Wall -Wextra -O1 -g -fsanitize=address,undefined $(INCLUDES) \
		$(PARSER_TEST_SRC) -o tp_asan
	./tp_asan
	$(CC) -std=c17 -Wall -Wextra -O1 -g -fsanitize=address,undefined $(INCLUDES) \
		$(JOBS_TEST_SRC) -o tj_asan
	./tj_asan
	$(CC) -std=c17 -Wall -Wextra -O1 -g -fsanitize=address,undefined $(INCLUDES) \
		$(SHELL_SRC) -o msh_asan
	bash ./test_shell.sh ./msh_asan

analyze:
	@if $(CC) -std=c17 -fanalyzer -fsyntax-only -x c /dev/null >/dev/null 2>&1; then \
		for f in shell.c parser.c exec.c builtins.c jobs.c signals.c; do \
			echo "-- analyze $$f"; \
			$(CC) -std=c17 -fanalyzer $(INCLUDES) -fsyntax-only $$f || exit 1; \
		done; \
	else \
		echo "analyze: skipped ($(CC) does not support -fanalyzer)"; \
	fi

ci: verify test asan analyze
	@echo "===== CI PASSED ====="

clean:
	$(RM) $(BIN) test_parser test_jobs jobctl_demo tp_asan tj_asan msh_asan *.o
