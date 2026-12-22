# Makefile — memkit capstone (M19.1). Same LOCAL-CI philosophy as M18:
# `make ci` runs the exact gate a CI server would run. CI is automation of the
# M17 tools, not magic.
#
# Targets:
#   make            build the static library + demo (default: 'all')
#   make test       build + run the unit tests (fails on any assertion)
#   make demo       build + run the integration demo
#   make bench      build + run the malloc-vs-arena-vs-pool benchmark
#   make verify     strict syntax gate (no output artifacts)
#   make asan       build+run tests under ASan+UBSan
#   make analyze    gcc -fanalyzer static analysis of the library sources
#   make coverage   build with --coverage, run tests, report gcov line coverage
#   make ci         verify -> test -> asan -> analyze  (the local CI gate)
#   make clean      remove all build artifacts
#
# [PLATFORM: GNU make; POSIX ar/gcc]

CC       ?= gcc
CFLAGS   := -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -O2 -g
DEPFLAGS := -MMD -MP          # emit .d files: auto header-dependency tracking

LIB      := libmemkit.a
LIB_SRC  := arena.c pool.c guard.c
LIB_OBJ  := $(LIB_SRC:.c=.o)

TEST_SRC := test_memkit.c
TESTBIN  := test_memkit
DEMOBIN  := demo
BENCHBIN := bench

.PHONY: all clean test demo bench verify asan analyze coverage ci

all: $(LIB) $(DEMOBIN)

$(LIB): $(LIB_OBJ)
	ar rcs $@ $^

# pattern rule: compile any .c to .o AND record its header deps (-MMD -MP).
%.o: %.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(TESTBIN): $(TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $(DEPFLAGS) $(TEST_SRC) -L. -lmemkit -o $@

$(DEMOBIN): demo.c $(LIB)
	$(CC) $(CFLAGS) $(DEPFLAGS) demo.c -L. -lmemkit -o $@

$(BENCHBIN): bench.c $(LIB)
	$(CC) $(CFLAGS) $(DEPFLAGS) bench.c -L. -lmemkit -o $@

test: $(TESTBIN)
	./$(TESTBIN)

demo: $(DEMOBIN)
	./$(DEMOBIN)

bench: $(BENCHBIN)
	./$(BENCHBIN)

verify:
	$(CC) $(CFLAGS) -fsyntax-only $(LIB_SRC) $(TEST_SRC) demo.c bench.c

asan:
	$(CC) -std=c17 -Wall -Wextra -O1 -g -fsanitize=address,undefined \
		$(TEST_SRC) $(LIB_SRC) -o test_asan
	./test_asan

analyze:
	@if $(CC) -fanalyzer -fsyntax-only -x c /dev/null >/dev/null 2>&1; then \
		for f in $(LIB_SRC); do \
			echo "-- analyze $$f"; \
			$(CC) -fanalyzer -fsyntax-only $$f || exit 1; \
		done; \
	else \
		echo "analyze: skipped ($(CC) does not support -fanalyzer)"; \
	fi

coverage:
	$(CC) -std=c17 -O0 -g --coverage -c arena.c -o cov_arena.o
	$(CC) -std=c17 -O0 -g --coverage -c pool.c  -o cov_pool.o
	$(CC) -std=c17 -O0 -g --coverage -c guard.c -o cov_guard.o
	$(CC) -std=c17 -O0 -g --coverage -c $(TEST_SRC) -o cov_test.o
	$(CC) --coverage cov_arena.o cov_pool.o cov_guard.o cov_test.o -o test_cov
	./test_cov
	gcov cov_arena.o cov_pool.o cov_guard.o   # point gcov at objects for .gcno

# LOCAL CI: fail-fast chain. Any step's non-zero exit aborts the build.
ci: verify test asan analyze
	@echo "===== CI PASSED ====="

clean:
	$(RM) $(LIB_OBJ) $(LIB) $(TESTBIN) $(DEMOBIN) $(BENCHBIN) \
		test_asan test_cov cov_*.o *.d *.gcno *.gcda *.gcov

-include $(LIB_OBJ:.o=.d) $(TEST_SRC:.c=.d) demo.d bench.d
