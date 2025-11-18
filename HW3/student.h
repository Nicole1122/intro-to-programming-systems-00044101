#ifndef student_H
#define student_H
#include "common.h"

struct student {
	char *name;
	int age;
	int id;
};

typedef struct student student_t;

student_t *student_clone(const student_t *student);
void student_destroy(student_t *student);
void student_print(student_t *student);

#endif
