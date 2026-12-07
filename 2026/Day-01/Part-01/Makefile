CC          := clang
BASE_FLAGS  := -Wall -Wextra -pedantic

SANE_FLAGS  := $(BASE_FLAGS) -fsanitize=address -fsanitize=undefined -g -fno-omit-frame-pointer
DEBUG_FLAGS := $(BASE_FLAGS) -g
REL_FLAGS   := $(BASE_FLAGS) -O3 -DNDEBUG

SRC         := src
BUILD       := build
SRCS        := $(SRC)/main.c $(SRC)/input.c $(SRC)/vector.c
HDRS        := $(SRC)/input.h $(SRC)/vector.h

SANE_DIR    := $(BUILD)/sane
DEBUG_DIR   := $(BUILD)/debug
REL_DIR     := $(BUILD)/release

SANE_OBJS   := $(patsubst $(SRC)/%.c,$(SANE_DIR)/%.o,$(SRCS))
DEBUG_OBJS  := $(patsubst $(SRC)/%.c,$(DEBUG_DIR)/%.o,$(SRCS))
REL_OBJS    := $(patsubst $(SRC)/%.c,$(REL_DIR)/%.o,$(SRCS))

.PHONY: sane debug release clean

sane: $(SANE_DIR)/main.exe
debug: $(DEBUG_DIR)/main.exe
release: $(REL_DIR)/main.exe

$(SANE_DIR)/main.exe: $(SANE_OBJS)
	$(CC) $(SANE_FLAGS) -o $@ $(SANE_OBJS)

$(SANE_DIR)/%.o: $(SRC)/%.c $(HDRS)
	@if not exist $(subst /,\,$(@D)) mkdir $(subst /,\,$(@D))
	$(CC) $(SANE_FLAGS) -c $< -o $@

$(DEBUG_DIR)/main.exe: $(DEBUG_OBJS)
	$(CC) $(DEBUG_FLAGS) -o $@ $(DEBUG_OBJS)

$(DEBUG_DIR)/%.o: $(SRC)/%.c $(HDRS)
	@if not exist $(subst /,\,$(@D)) mkdir $(subst /,\,$(@D))
	$(CC) $(DEBUG_FLAGS) -c $< -o $@

$(REL_DIR)/main.exe: $(REL_OBJS)
	$(CC) $(REL_FLAGS) -o $@ $(REL_OBJS)

$(REL_DIR)/%.o: $(SRC)/%.c $(HDRS)
	@if not exist $(subst /,\,$(@D)) mkdir $(subst /,\,$(@D))
	$(CC) $(REL_FLAGS) -c $< -o $@

clean:
	@if exist $(BUILD) rmdir /S /Q $(BUILD)