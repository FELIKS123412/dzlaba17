CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Idzlaba17/src
LDFLAGS = -lm

ifeq ($(OS),Windows_NT)
EXE = .exe
else
EXE =
endif

TARGET = arrays$(EXE)
TEST_TARGET = test_arrays$(EXE)

SRC = dzlaba17/src/main.c dzlaba17/src/arrays.c
TEST_SRC = tests/test_arrays.c dzlaba17/src/arrays.c

.PHONY: all test run clean

all: $(TARGET)

$(TARGET): $(SRC) dzlaba17/src/arrays.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

$(TEST_TARGET): $(TEST_SRC) dzlaba17/src/arrays.h
	$(CC) $(CFLAGS) $(TEST_SRC) -o $(TEST_TARGET) $(LDFLAGS)

test: $(TEST_TARGET)
ifeq ($(OS),Windows_NT)
ifdef MSYSTEM
	./$(TEST_TARGET)
else
	.\$(TEST_TARGET)
endif
else
	./$(TEST_TARGET)
endif

run: $(TARGET)
ifeq ($(OS),Windows_NT)
ifdef MSYSTEM
	./$(TARGET)
else
	.\$(TARGET)
endif
else
	./$(TARGET)
endif

clean:
ifeq ($(OS),Windows_NT)
ifdef MSYSTEM
	rm -f $(TARGET) $(TEST_TARGET) arrays arrays.exe test_arrays test_arrays.exe *.o
else
	if exist $(TARGET) del /Q /F $(TARGET)
	if exist $(TEST_TARGET) del /Q /F $(TEST_TARGET)
	if exist *.o del /Q /F *.o
endif
else
	rm -f $(TARGET) $(TEST_TARGET) arrays arrays.exe test_arrays test_arrays.exe *.o
endif
