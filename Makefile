# C EĞİTİM — STARTER KIT MAKEFILE
# Ortam: WSL2 Ubuntu 24.04 — TAM TOOLCHAIN (gcc 13.3, clang 18.1, valgrind 3.22, gdb 15.1).
# Kullanım: make verify SRC=code/M02/ornek.c   (tek dosya)
#           make verify                          (code/ altındaki tüm .c)
# Derleyici seç: make verify CC=clang

CC      ?= gcc
STD     := -std=c17
WARN    := -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
DBG     := -g3 -O0
OPT     := -O2
SAN     := -fsanitize=address,undefined -fno-omit-frame-pointer
ANALYZE := -fanalyzer

# Hedef kaynak: SRC=... ver; yoksa code/ altındaki tüm .c
SRC ?=
ifeq ($(strip $(SRC)),)
  SRCS := $(wildcard code/*.c code/*/*.c code/*/*/*.c)
else
  SRCS := $(SRC)
endif

ASM_DIR ?= build/asm

.PHONY: all verify analyze asan ubsan san valgrind test asm clean help

help:
	@echo "Hedefler: verify | analyze | san | asan | ubsan | valgrind | asm | test | clean"
	@echo "Örnek:   make verify SRC=code/M02/ornek.c"
	@echo "Derleyici: make verify CC=clang"

# Zorunlu kapı: strict derleme.
verify:
	@echo ">> verify (strict): $(SRCS)"
	@tmp="$$(mktemp -d)" && trap 'rm -rf "$$tmp"' EXIT; \
	for f in $(SRCS); do \
	  echo "-- $$f"; \
	  $(CC) $(STD) $(WARN) $(DBG) "$$f" -o "$$tmp/prog" || exit 1; \
	done
	@echo ">> VERIFY PASS"

# GCC statik analiz — derleme öncesi/sonrası ek güvenlik katmanı.
analyze:
	@if $(CC) $(ANALYZE) -fsyntax-only -x c /dev/null >/dev/null 2>&1; then \
	  for f in $(SRCS); do \
	    echo "-- analyze $$f"; \
	    $(CC) $(STD) $(ANALYZE) -fsyntax-only "$$f" || true; \
	  done; \
	else \
	  echo "analyze: skipped ($(CC) does not support $(ANALYZE))"; \
	fi

# ASan + UBSan birlikte: derle + çalıştır (runtime VAR — WSL2 Ubuntu).
san:
	@echo ">> san (ASan+UBSan): $(SRCS)"
	@tmp="$$(mktemp -d)" && trap 'rm -rf "$$tmp"' EXIT; \
	for f in $(SRCS); do \
	  echo "-- san $$f"; \
	  $(CC) $(STD) $(WARN) $(DBG) $(SAN) "$$f" -o "$$tmp/prog" || exit 1; \
	  ASAN_OPTIONS=detect_leaks=1 "$$tmp/prog" || exit 1; \
	done
	@echo ">> SAN PASS"

asan:
	@tmp="$$(mktemp -d)" && trap 'rm -rf "$$tmp"' EXIT; \
	for f in $(SRCS); do \
	  $(CC) $(STD) $(WARN) $(DBG) -fsanitize=address -fno-omit-frame-pointer "$$f" -o "$$tmp/prog" || exit 1; \
	  "$$tmp/prog" || exit 1; \
	done

ubsan:
	@tmp="$$(mktemp -d)" && trap 'rm -rf "$$tmp"' EXIT; \
	for f in $(SRCS); do \
	  $(CC) $(STD) $(WARN) $(DBG) -fsanitize=undefined -fno-sanitize-recover=all "$$f" -o "$$tmp/prog" || exit 1; \
	  "$$tmp/prog" || exit 1; \
	done

# Valgrind memcheck (runtime VAR — WSL2 Ubuntu). Sanitizer'sız -g build üzerinde.
valgrind:
	@tmp="$$(mktemp -d)" && trap 'rm -rf "$$tmp"' EXIT; \
	for f in $(SRCS); do \
	  echo "-- valgrind $$f"; \
	  $(CC) $(STD) $(WARN) $(DBG) "$$f" -o "$$tmp/prog" || exit 1; \
	  valgrind --leak-check=full --error-exitcode=1 -q "$$tmp/prog" || exit 1; \
	done
	@echo ">> VALGRIND CLEAN"

# Intel-syntax assembly üret (code/ dizinini kirletmez).
asm:
	@for f in $(SRCS); do \
	  out="$(ASM_DIR)/$${f%.c}.s"; \
	  mkdir -p "$$(dirname "$$out")"; \
	  echo "-- asm $$f -> $$out"; \
	  $(CC) $(STD) $(OPT) -S -masm=intel "$$f" -o "$$out" || exit 1; \
	done

# Tek-dosyalık basit test koşucusu: tek seferde strict derle + çalıştır.
test:
	@tmp="$$(mktemp -d)" && trap 'rm -rf "$$tmp"' EXIT; \
	for f in $(SRCS); do \
	  echo "-- test $$f"; \
	  $(CC) $(STD) $(WARN) $(DBG) "$$f" -o "$$tmp/prog" || exit 1; \
	  echo "RUN $$f:"; \
	  "$$tmp/prog" || exit 1; \
	done

clean:
	@rm -rf "$(ASM_DIR)"
