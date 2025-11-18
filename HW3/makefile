# Compiler
CC = gcc

# CCLINK
CCLINK=$(CC)
# Compiler flags
CFLAGS = -Wall -g -std=c99

# Object files
OBJS = main.o stack.o student.o

prog.exe: $(OBJS)
	$(CCLINK) $(OBJS) -o prog.exe

student.o: student.c student.h
	$(CC) $(CFLAGS) -c student.c
	
stack.o: stack.c stack.h 
	$(CC) $(CFLAGS) -c stack.c
	
main.o: main.c student.h stack.h
	$(CC) $(CFLAGS) -c main.c
	
clean: 
	rm -rf *.o*
