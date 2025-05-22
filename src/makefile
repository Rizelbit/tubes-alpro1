CC = gcc
CFLAGS = -g -Wall -I.
BUILD = build

SRC = main.c \
      c/auth.c \
      c/denah.c \
      c/user.c \
      c/utils.c \
      c/queue.c 

OBJ = $(patsubst %.c,$(BUILD)/%.o,$(notdir $(SRC)))
TARGET = $(BUILD)/program

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD)/main.o: main.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/auth.o: c/auth.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/denah.o: c/denah.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/user.o: c/user.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/utils.o: c/utils.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/queue.o: c/queue.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)
