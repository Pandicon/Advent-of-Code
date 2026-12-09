SRC         := src
LIB         := ../../lib
BUILD       := build
SRCS        := $(SRC)/main.c $(LIB)/hashset.c $(LIB)/input.c $(LIB)/linked_list.c $(LIB)/vector.c
HDRS        := $(LIB)/hashset.h $(LIB)/input.h $(LIB)/linked_list.h $(LIB)/vector.h

CC          := clang
BASE_FLAGS  := -Wall -Wextra -pedantic -I$(LIB)

SANE_FLAGS  := $(BASE_FLAGS) -fsanitize=address -fsanitize=undefined -g -fno-omit-frame-pointer
DEBUG_FLAGS := $(BASE_FLAGS) -g
REL_FLAGS   := $(BASE_FLAGS) -O3 -DNDEBUG

SANE_DIR    := $(BUILD)/sane
DEBUG_DIR   := $(BUILD)/debug
REL_DIR     := $(BUILD)/release

SANE_OBJS   := $(patsubst %.c,$(SANE_DIR)/%.o,$(notdir $(SRCS)))
DEBUG_OBJS  := $(patsubst %.c,$(DEBUG_DIR)/%.o,$(notdir $(SRCS)))
REL_OBJS    := $(patsubst %.c,$(REL_DIR)/%.o,$(notdir $(SRCS)))

vpath %.c $(SRC) $(LIB)

.PHONY: sane debug release clean

sane: $(SANE_DIR)/main.exe
debug: $(DEBUG_DIR)/main.exe
release: $(REL_DIR)/main.exe

$(SANE_DIR)/main.exe: $(SANE_OBJS)
	$(CC) $(SANE_FLAGS) -o $@ $(SANE_OBJS)

$(SANE_DIR)/%.o: %.c $(HDRS)
	@if not exist $(subst /,\,$(@D)) mkdir $(subst /,\,$(@D))
	$(CC) $(SANE_FLAGS) -c $< -o $@

$(DEBUG_DIR)/main.exe: $(DEBUG_OBJS)
	$(CC) $(DEBUG_FLAGS) -o $@ $(DEBUG_OBJS)

$(DEBUG_DIR)/%.o: %.c $(HDRS)
	@if not exist $(subst /,\,$(@D)) mkdir $(subst /,\,$(@D))
	$(CC) $(DEBUG_FLAGS) -c $< -o $@

$(REL_DIR)/main.exe: $(REL_OBJS)
	$(CC) $(REL_FLAGS) -o $@ $(REL_OBJS)

$(REL_DIR)/%.o: %.c $(HDRS)
	@if not exist $(subst /,\,$(@D)) mkdir $(subst /,\,$(@D))
	$(CC) $(REL_FLAGS) -c $< -o $@

clean:
	@if exist $(BUILD) rmdir /S /Q $(BUILD)