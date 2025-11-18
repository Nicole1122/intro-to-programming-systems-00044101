#ifndef STACK_H
#define STACK_H
#include "common.h"

typedef void * elem_t;
typedef elem_t (*clone_t)(elem_t e);
typedef void (*destroy_t)(elem_t e);
typedef void (*print_t)(elem_t e);

struct stack;

// Function prototype
struct stack *stack_create(int max_size, clone_t clone_func, destroy_t destroy_func, print_t print_func);
enum result stack_destroy(struct stack *s);
enum result stack_push(struct stack *s, elem_t new_member);
void stack_pop(struct stack *s);
elem_t stack_peek(struct stack *s);
size_t stack_size(struct stack *s);
bool stack_is_empty(struct stack *s);
size_t stack_capacity(struct stack *s);
void stack_print(struct stack *s);

#endif /* STACK_H */

