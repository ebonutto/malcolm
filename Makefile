NAME := malcolm

CC := gcc
CFLAGS := -Wall -Wextra -Werror

SRC_DIR := src
INC_DIR := include
BUILD_DIR := .build

CPPFLAGS := -I$(INC_DIR) -MMD -MP

SRCS := $(shell find $(SRC_DIR) -type f -name "*.c")
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

IP_FORWARD_FILE := /proc/sys/net/ipv4/ip_forward

.PHONY: all clean fclean re forward blackhole

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

forward:
	@echo 1 | sudo tee $(IP_FORWARD_FILE) > /dev/null
	@echo "IP forwarding enabled"

blackhole:
	@echo 0 | sudo tee $(IP_FORWARD_FILE) > /dev/null
	@echo "IP forwarding disabled (blackhole mode)"

-include $(DEPS)
