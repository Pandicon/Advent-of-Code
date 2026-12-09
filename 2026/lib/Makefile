CC         := clang
CFLAGS     := -Wall -Wextra -pedantic -I. -fsanitize=address -fsanitize=undefined -g -fno-omit-frame-pointer

BUILD      := build
TEST_DIR   := tests

LIB_SRCS   := $(wildcard *.c)
LIB_HDRS   := $(wildcard *.h)
LIB_OBJS   := $(patsubst %.c,$(BUILD)/%.o,$(LIB_SRCS))

TEST_SRCS  := $(wildcard $(TEST_DIR)/*_tests.c)
TEST_BINS  := $(patsubst $(TEST_DIR)/%.c,$(BUILD)/$(TEST_DIR)/%.exe,$(TEST_SRCS))

.PHONY: test clean

test: $(TEST_BINS)
	@$(foreach bin,$(TEST_BINS),echo === Running $(notdir $(bin)) === && $(subst /,\,$(bin)) &&) echo All test suites passed!

$(BUILD)/$(TEST_DIR)/%_tests.exe: $(TEST_DIR)/%_tests.c $(LIB_OBJS) $(TEST_DIR)/test.h
	@if not exist $(subst /,\,$(@D)) mkdir $(subst /,\,$(@D))
	$(CC) $(CFLAGS) -o $@ $< $(LIB_OBJS)

$(BUILD)/%.o: %.c $(LIB_HDRS)
	@if not exist $(subst /,\,$(@D)) mkdir $(subst /,\,$(@D))
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@if exist $(BUILD) rmdir /S /Q $(BUILD)