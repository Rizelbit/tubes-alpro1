# This is a makefile for compiling your whole project.
# It is used to compile all the source files in the src directory and link them together.
# It is also used to clean up the build directory and remove all the object files and the executable.
# The makefile is used to compile the project using the gcc compiler.

# Things to explore:
# - Linux, MacOS, WSL for Windows
# - Makefile variables
# - Makefile rules
# - Makefile targets
# - Makefile dependencies
# - Makefile commands

# ---------------------- Example makefile for a C project ----------------------

# This is variable that specifies the compiler to use.
CC = gcc

# This is variable that specifies the compiler flags to use.
CFLAGS = -g -Wall -Iheader

# This is variable that specifies target compile directory.
TARGET_DIR = build

# This is variable that specifies the name of the executable file.
TARGET = $(TARGET_DIR)/main

# This is variable that specifies the source files to compile.
SRCS = $(wildcard *.c) \
	$(wildcard c/*.c)

# This is variable that specifies the object files to create.
OBJS = $(SRCS:.c=.o)
OBJS := $(patsubst %.o,$(TARGET_DIR)/%.o,$(OBJS))

# TODO: Explore best practices for makefiles
# HINT: Do step by step compilation and linking (e.g. compile all .c files to .o files, then link them together to create the executable)
# HINT: Specify output directory for object files and executable (e.g. build/) and ignore the build directory in the git repository

# This is default target that is used to compile the project.
all: $(TARGET)

# Buat executable
$(TARGET): $(OBJS)
	@echo "Linking..."
	@mkdir -p $(TARGET_DIR)
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c → .o (object file)
$(TARGET_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# This target is used to compile all the source files in the src directory and link them together.
clean:
	rm -rf $(TARGET_DIR)
	find . -name '*.o' -delete

run: 
	./$(TARGET)
