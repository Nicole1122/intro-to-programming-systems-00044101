#include "stack.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct stack {
    elem_t *data; //the elements of the stack itself
    size_t top; //-1 for an empty stack
    size_t max_size;
    clone_t clone_func;
    destroy_t destroy_func;
    print_t print_func;
};

// Function to create a new stack
struct stack *stack_create(int max_size, clone_t clone_func, destroy_t destroy_func, print_t print_func) {

    // Allocate memory for the stack structure
    struct stack *newstack = malloc(sizeof(struct stack));
    if (!newstack) {
        return NULL;  // Allocation failed
    }

    // Allocate memory for the stack elements
    newstack->data = malloc(max_size * sizeof(elem_t));
    if (!newstack->data) {
        free(newstack);  // Cleanup allocated stack structure
        return NULL;  // Allocation failed
    }

    // Initialize stack properties
    newstack->top = -1; //means the stack is empty
    newstack->max_size = max_size;
    newstack->clone_func = clone_func;
    newstack->destroy_func = destroy_func;
    newstack->print_func = print_func;

    return newstack;
}

// Function to destroy a stack
enum result stack_destroy(struct stack* s) {
    if (!s) {
        return FAIL;  // Stack pointer is NULL
    }

    if (s->data) {
        for (int i = (int)(s->top); i >= 0; i--) {
            if (s->destroy_func) {
                //printf("%d\n", i);
                s->destroy_func(s->data[i]);
            }
        }
        free(s->data);
    }

    free(s);

    return SUCCESS;
}

// Function to push a new member onto the stack
enum result stack_push(struct stack *s, elem_t new_member) {

    if (!s) {
        return FAIL;  // Stack is NULL
    }

    if (s->top == s->max_size-1) {
        return FAIL;  // Stack is full   
    }

    // Increment top index and copy new_member to the stack
    s->top++;

    if (s->clone_func) {
        s->data[s->top] = s->clone_func(new_member);
    } else {
        // Default behavior: shallow copy if clone function is not provided
        s->data[s->top] = new_member;
    }

    return SUCCESS;
}

void stack_pop(struct stack *s) {

	if ((int)s->top > -1) { //e.g the stack has 2 members at least
		s->destroy_func(s->data[s->top]);
        s->top--;
	}
}


elem_t stack_peek(struct stack *s) {
	if ((int)s->top > -1) {
        // printf("inside s->top > 0 \n");
		return s->data[s->top];
	}
	return NULL;
}

size_t stack_size(struct stack *s) {
	if (!s) {
		return 0;
	}
	return s->top+1;
}

bool stack_is_empty(struct stack *s) {
	if (!s) {
		return true;
	}
	return (int)s->top == -1; //if the stack isn't empty, then we'll get false
}

size_t stack_capacity(struct stack *s) {
	if (!s) {
		return 0;
	}
	return s->max_size - s->top - 1;
}

void stack_print(struct stack *s) {
	if (!s) {
		printf("Error: NULL stack\n");
		return;
	}
	for (int i=(int)(s->top); i>=0; i--) {
        s->print_func(s->data[i]);
	}
}
