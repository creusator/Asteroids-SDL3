CC        = gcc
WARN      = -Wall -Wextra -std=c11 -g -Iinclude
SDL_CF    = $(shell pkg-config --cflags sdl3 sdl3-ttf)
SDL_LIBS  = $(shell pkg-config --libs sdl3 sdl3-ttf) -lm
SAN       = -fsanitize=address,undefined

SRC       = $(wildcard src/*.c)
GUI_SRC   = src/main.c src/renderer.c src/user_interface.c
LOGIC_SRC = $(filter-out $(GUI_SRC),$(SRC))
TEST_SRC  = $(wildcard tests/*.c)

TARGET    = asteroids
TEST_BIN  = run_tests

$(TARGET): $(SRC)
	$(CC) $(WARN) $(SDL_CF) $(SRC) -o $@ $(SDL_LIBS)

$(TEST_BIN): $(LOGIC_SRC) $(TEST_SRC)
	$(CC) $(WARN) $(SAN) $(LOGIC_SRC) $(TEST_SRC) -o $@ -lm

test: $(TEST_BIN)
	./$(TEST_BIN)

.PHONY: test clean
clean:
	rm -f $(TARGET) $(TEST_BIN)
