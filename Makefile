# Native builds use only a C99 compiler. The ROM is checked into Git.
CC ?= cc
CFLAGS ?= -std=c99 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS += -Isrc
CORE = src/vm.c src/game.c src/levels.c
HEADERS = src/game.h src/vm.h src/rom.h
OUT = build
ifeq ($(OS),Windows_NT)
  EXE = .exe
  FRONT = platform/windows.c src/draw.c
  GUI_LIBS = -mwindows -lgdi32 -luser32
else
  FRONT = platform/terminal.c
endif

.PHONY: all test check rom web web-test release
all: $(OUT)/krutetskiy-misticheskiy-mayak$(EXE)

$(OUT):
	mkdir $(OUT)

$(OUT)/krutetskiy-misticheskiy-mayak$(EXE): $(CORE) $(HEADERS) $(FRONT) src/draw.h | $(OUT)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(FRONT) $(CORE) -o $@ $(LDFLAGS) $(GUI_LIBS)

$(OUT)/test-vm$(EXE): tests/vm_test.c src/vm.c src/vm.h | $(OUT)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/vm_test.c src/vm.c -o $@ $(LDFLAGS)

$(OUT)/test-game$(EXE): tests/game_test.c $(CORE) $(HEADERS) | $(OUT)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/game_test.c $(CORE) -o $@ $(LDFLAGS)

test: $(OUT)/test-vm$(EXE) $(OUT)/test-game$(EXE)
	./$(OUT)/test-vm$(EXE)
	./$(OUT)/test-game$(EXE)

rom:
	node tools/assemble.mjs

check:
	node tools/assemble.mjs --check
	node tests/assembler_test.mjs

web:
	node tools/web.mjs

web-test: web
	node tests/web_test.mjs

release: check
	node tools/release.mjs
