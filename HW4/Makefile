# Define compiler and flags
CC = gcc
CCLINK = $(CC)
CFLAGS = -g -Wall  -std=c99

# Rule to build the grades shared library
libgrades.so: grades.o 
	$(CCLINK) -shared grades.o -o libgrades.so  -L. -llinked-list
	rm -rf grades.o

# Rule to compile the grades source file into an object file
grades.o: grades.c grades.h linked-list.h
	$(CC) $(CFLAGS) -c -fPIC grades.c 

# Clean up generated files
clean:
	rm -rf grades.o libgrades.so

# Default target
#all: libgrades.so