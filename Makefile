TARGET := rexc

SRC_DIR := src
INCLUDE_DIR := include
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj
BIN_DIR := $(BUILD_DIR)/bin

CC := gcc
CFLAGS := -Wall -Werror -I$(INCLUDE_DIR) -std=c11 -Wextra -Wpedantic -Wshadow -Wformat=2 -g3 -Og -fstack-protector-all -fsanitize=address -fsanitize=undefined

SRC_FILES := main.c fs.c source.c darray.c parser.c token.c arena.c scratch.c ast.c node.c

TARGET_PATH := $(BIN_DIR)/$(TARGET)
SRCS_PATH := $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS_PATH := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS_PATH))

$(TARGET_PATH): $(OBJS_PATH)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR)
