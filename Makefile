CC      := gcc
AR      := ar
ARFLAGS := rcs
CFLAGS  := -Wall -Wextra -Werror -pedantic -std=c99 -I./include \
           -Wshadow -Wformat=2 -Wconversion -Wstrict-prototypes  \
           -Wmissing-prototypes -Wnull-dereference              \
           -Wdouble-promotion -Wundef -Wwrite-strings             \
           -Wfloat-equal -Wcast-qual -Wpointer-arith              \
           -fstack-protector-strong -fno-common -fPIC
LDFLAGS := -lm
VALGRIND := valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=1

SRC_DIR   := src
TEST_DIR  := tests
BUILD_DIR := build
OBJ_DIR   := $(BUILD_DIR)/obj
LIB_DIR   := $(BUILD_DIR)/lib
DIST_DIR  := dist

SRCS      := $(wildcard $(SRC_DIR)/*.c)
OBJS      := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

LIB_NAME  := rawmath
STATIC_LIB := $(LIB_DIR)/lib$(LIB_NAME).a
SHARED_LIB := $(LIB_DIR)/lib$(LIB_NAME).so

TEST_SRCS := $(shell find $(TEST_DIR) -name "test_*.c")
TEST_BINS := $(patsubst %.c, $(BUILD_DIR)/%, $(TEST_SRCS))

.PHONY: all build test valgrind clean format dist

all: build test

$(OBJ_DIR) $(LIB_DIR):
	mkdir -p $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

build: $(STATIC_LIB) $(SHARED_LIB)

$(STATIC_LIB): $(OBJS) | $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^

$(SHARED_LIB): $(OBJS) | $(LIB_DIR)
	$(CC) $(CFLAGS) -shared -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/$(TEST_DIR)/%: $(TEST_DIR)/%.c $(STATIC_LIB)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< $(STATIC_LIB) -o $@ $(LDFLAGS)

test: build $(TEST_BINS)
	@echo "---- Executing tests ----"
	@for exe in $(TEST_BINS); do \
		echo "---- Running $$exe ----"; \
		./$$exe || exit 1; \
	done
	@echo "---- Tests Completed ----"

valgrind: build $(TEST_BINS)
	@echo "---- Starting Valgrind ----"
	@for exe in $(TEST_BINS); do \
		echo "---- VALGRIND $$exe ----"; \
		$(VALGRIND) ./$$exe || exit 1; \
	done

dist: build
	mkdir -p $(DIST_DIR)/include/rawmath
	mkdir -p $(DIST_DIR)/lib
	cp include/rawmath/*.h $(DIST_DIR)/include/rawmath/
	cp $(STATIC_LIB) $(SHARED_LIB) $(DIST_DIR)/lib/
	@echo "---- Distribution created in $(DIST_DIR)/ ----"

format:
	@echo "---- Formatting code ----"
	@find include src tests -name "*.[ch]" -exec clang-format -i -style=Microsoft {} +
	@echo "---- Formatting completed ----"

clean:
	rm -rf $(BUILD_DIR) $(DIST_DIR)
