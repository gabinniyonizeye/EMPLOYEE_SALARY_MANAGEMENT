# Makefile for Employee Salary Management System

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = employee_salary_management
SOURCE = employee_salary_management.c

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

# Clean compiled files
clean:
	rm -f $(TARGET) *.o *.obj *.exe *.pdb *.ilk

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run