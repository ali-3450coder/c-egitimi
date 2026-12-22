# Makefile — M18: a real build with incremental compilation, auto-generated
# header dependencies, and a LOCAL CI pipeline. The key idea of this module:
# `make ci` runs the very same gate a CI server (GitHub Actions) would run —
# CI is just automation of the tools from M17, not magic.
#
# Targets:
#   make            build the static library (default: 'all')
#   make test       build + run the unit tests (fails on any assertion)
#   make verify     strict syntax gate (no output artifacts)
#   make asan       build+run tests under ASan+UBSan
#   make analyze    gcc -fanalyzer static analysis
#   make coverage   build with --coverage, run tests, report gcov line coverage
#   make ci         verify -> test -> asan -> analyze  (the local CI gate)
#   make clean      remove all build artifacts
#
# [PLATFORM: GNU make; POSIX ar/gcc]

CC       ?= gcc
CFLAGS   := -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -O2 -g
DEPFLAGS := -MMD -MP          # emit .d files: auto header-dependency tracking

LIB      := libstrutil.a
LIB_SRC  := strutil.c
LIB_OBJ  := $(LIB_SRC:.c=.o)
TEST_SRC := test_strutil.c
TESTBIN  := test_strutil

.PHONY: all clean test verify asan analyze coverage ci

all: $(LIB)

# archive the compiled objects into a static library
$(LIB): $(LIB_OBJ)
	ar rcs $@ $^

# pattern rule: compile any .c to .o AND record its header deps (-MMD -MP).
# Change strutil.h and only the dependent objects rebuild — incremental build.
%.o: %.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(TESTBIN): $(TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $(DEPFLAGS) $(TEST_SRC) -L. -lstrutil -o $@

test: $(TESTBIN)
	./$(TESTBIN)

verify:
	$(CC) $(CFLAGS) -fsyntax-only $(LIB_SRC) $(TEST_SRC)

asan:
	$(CC) -std=c17 -Wall -Wextra -O1 -g -fsanitize=address,undefined \
		$(TEST_SRC) $(LIB_SRC) -o test_asan
	./test_asan

analyze:
	@if $(CC) -fanalyzer -fsyntax-only -x c /dev/null >/dev/null 2>&1; then \
		$(CC) -fanalyzer -fsyntax-only $(LIB_SRC); \
	else \
		echo "analyze: skipped ($(CC) does not support -fanalyzer)"; \
	fi

coverage:
	$(CC) -std=c17 -O0 -g --coverage -c $(LIB_SRC) -o cov_strutil.o
	$(CC) -std=c17 -O0 -g --coverage -c $(TEST_SRC) -o cov_test.o
	$(CC) --coverage cov_strutil.o cov_test.o -o test_cov
	./test_cov
	gcov cov_strutil.o   # point gcov at the object so it finds cov_strutil.gcno

# LOCAL CI: fail-fast chain. Any step's non-zero exit aborts the build.
# A GitHub Actions job runs the identical steps (see ci.yml).
ci: verify test asan analyze
	@echo "===== CI PASSED ====="

clean:
	$(RM) $(LIB_OBJ) $(LIB) $(TESTBIN) test_asan test_cov \
		cov_strutil.o cov_test.o *.d *.gcno *.gcda *.gcov

# pull in auto-generated dependency files (safe if they don't exist yet)
-include $(LIB_OBJ:.o=.d) $(TEST_SRC:.c=.d)
