# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
AR = ar
ARFLAGS = rcs

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BIN_DIR = bin
TEST_DIR = tests

# Output files
LIB = $(BIN_DIR)/libdatalib.a
MAIN = $(BIN_DIR)/main
TEST_BIN = $(BIN_DIR)/tests

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:.c=.o)

# All targets
all: $(LIB) $(MAIN)

# Build library
$(LIB): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(AR) $(ARFLAGS) $@ $^

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build main executable
$(MAIN): main.c $(LIB)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< -L$(BIN_DIR) -ldatalib

# Build and run tests
test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(LIB)
	@mkdir -p $(BIN_DIR)
	@if [ -f $(TEST_DIR)/testLinkedList.c ]; then \
		$(CC) $(CFLAGS) -o $@ $(TEST_DIR)/testLinkedList.c -L$(BIN_DIR) -ldatalib; \
	else \
		echo "Warning: No test file found at $(TEST_DIR)/testLinkedList.c"; \
	fi

# Development target (compile and run main)
development: $(MAIN)
	./$(MAIN)

# Clean build artifacts
clean:
	rm -f $(OBJECTS)
	rm -rf $(BIN_DIR)

# Phony targets
.PHONY: all test development clean
