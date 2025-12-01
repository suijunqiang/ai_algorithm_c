# Project name
PROJECT_NAME = ai_algorithm_c

# Compiler settings
CC = gcc
AR = ar
RANLIB = ranlib
CFLAGS = -Wall -Wextra -Iinclude -Iinclude/linear_regression -Iinclude/logistic_regression -g -O2

# Library names
STATIC_LIB = lib$(PROJECT_NAME).a
DYNAMIC_LIB = lib$(PROJECT_NAME).dll

# Source and include directories
SRC_DIR = src
INC_DIR = include
EXAMPLES_DIR = examples

# Algorithm-specific directories
LINEAR_REG_DIR = linear_regression
LOGISTIC_REG_DIR = logistic_regression

# Get all source files from all directories
CORE_SRCS = $(wildcard $(SRC_DIR)/*.c)
LINEAR_REG_SRCS = $(wildcard $(SRC_DIR)/$(LINEAR_REG_DIR)/*.c)
LOGISTIC_REG_SRCS = $(wildcard $(SRC_DIR)/$(LOGISTIC_REG_DIR)/*.c)

# Combine all source files
ALL_SRCS = $(CORE_SRCS) $(LINEAR_REG_SRCS) $(LOGISTIC_REG_SRCS)

# Generate object files
OBJS = $(ALL_SRCS:.c=.o)

# Example programs
LINEAR_REG_EXAMPLE = $(EXAMPLES_DIR)/$(LINEAR_REG_DIR)/linear_regression_example
LOGISTIC_REG_EXAMPLE = $(EXAMPLES_DIR)/$(LOGISTIC_REG_DIR)/logistic_regression_example

# Example source files
LINEAR_REG_EXAMPLE_SRC = $(EXAMPLES_DIR)/$(LINEAR_REG_DIR)/linear_regression_example.c
LOGISTIC_REG_EXAMPLE_SRC = $(EXAMPLES_DIR)/$(LOGISTIC_REG_DIR)/logistic_regression_example.c

# Main targets
all: static_lib dynamic_lib linear_reg_example logistic_reg_example

# Build static library
static_lib: $(STATIC_LIB)

$(STATIC_LIB): $(OBJS)
	$(AR) rcs $@ $^
	$(RANLIB) $@

# Build dynamic library
# Note: On Windows, we use .dll extension but compile as a shared library
dynamic_lib: $(DYNAMIC_LIB)

$(DYNAMIC_LIB): $(OBJS)
	$(CC) -shared -o $@ $^ -Wl,--out-implib,lib$(PROJECT_NAME).lib

# Build linear regression example
linear_reg_example: $(LINEAR_REG_EXAMPLE)

$(LINEAR_REG_EXAMPLE): $(LINEAR_REG_EXAMPLE_SRC) $(STATIC_LIB)
	$(CC) $(CFLAGS) -o $@ $< -L. -l$(PROJECT_NAME)

# Build logistic regression example
logistic_reg_example: $(LOGISTIC_REG_EXAMPLE)

$(LOGISTIC_REG_EXAMPLE): $(LOGISTIC_REG_EXAMPLE_SRC) $(STATIC_LIB)
	$(CC) $(CFLAGS) -o $@ $< -L. -l$(PROJECT_NAME)

# General compilation rule
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Clean target
clean:
	rm -f $(OBJS) $(STATIC_LIB) $(DYNAMIC_LIB) lib$(PROJECT_NAME).lib \
	      $(LINEAR_REG_EXAMPLE) $(LOGISTIC_REG_EXAMPLE)

# Install target (optional)
install:
	@echo "Installing library..."
	@mkdir -p $(DESTDIR)/usr/local/lib
	@mkdir -p $(DESTDIR)/usr/local/include
	@mkdir -p $(DESTDIR)/usr/local/include/$(LINEAR_REG_DIR)
	@mkdir -p $(DESTDIR)/usr/local/include/$(LOGISTIC_REG_DIR)
	@cp $(STATIC_LIB) $(DESTDIR)/usr/local/lib/
	@cp $(DYNAMIC_LIB) $(DESTDIR)/usr/local/lib/ 2>/dev/null || true
	@cp $(INC_DIR)/*.h $(DESTDIR)/usr/local/include/
	@cp $(INC_DIR)/$(LINEAR_REG_DIR)/*.h $(DESTDIR)/usr/local/include/$(LINEAR_REG_DIR)/ 2>/dev/null || true
	@cp $(INC_DIR)/$(LOGISTIC_REG_DIR)/*.h $(DESTDIR)/usr/local/include/$(LOGISTIC_REG_DIR)/ 2>/dev/null || true
	@echo "Installation completed."

# Dependencies
$(OBJS): $(INC_DIR)/ai_algorithm.h

# Phony targets
.PHONY: all static_lib dynamic_lib linear_reg_example logistic_reg_example clean install
