#include "student.h"
#include <stdlib.h>
#include <string.h>


student_t* student_clone(const student_t* student) {
	if (!student) {
		return NULL;
	}
	student_t* clone = (student_t*)malloc(sizeof(student_t));
	if (!clone) {
		free(clone);
		return NULL;
	}
	clone->name = malloc(strlen(student->name) + 1);
	if (!clone->name) {
		free(clone->name);
		return NULL;
	}
	strcpy(clone->name, student->name);
	clone->age = student->age;
	clone->id = student->id;
	return clone;
}

void student_destroy(student_t *student) {
	if (student) {
		free(student->name); //others shouldn't be fred because they are not pointers
		free(student); //now the whole entity is getting fred
	}
}

void student_print(student_t *student) {
	if (student != NULL) {
		if (student == NULL || student->name == NULL) return;
		printf("student name: %s, age: %d, id: %d.\n", student->name, student->age, student->id);
	}
}


