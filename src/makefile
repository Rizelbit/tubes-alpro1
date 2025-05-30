CC = gcc
CFLAGS = -g -Wall -I.
TARGET_DIR = ../build
TARGET = $(TARGET_DIR)/program

SRCS = main.c $(wildcard c/*.c)
OBJS = $(patsubst %.c,$(TARGET_DIR)/%.o,$(filter %.c,$(SRCS))) \
       $(patsubst c/%.c,$(TARGET_DIR)/c/%.o,$(filter c/%.c,$(SRCS)))

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(TARGET_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(TARGET_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET_DIR)/c/%.o: c/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(TARGET_DIR)
	find . -name '*.o' -delete

run:
	./$(TARGET)