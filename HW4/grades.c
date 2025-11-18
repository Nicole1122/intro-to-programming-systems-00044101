#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grades.h"
#include "linked-list.h"

//define a course structure
struct course {
    char* name;
    int grade;
};

//define a student structure
struct student {
    char* name;
    int id;
    struct list* courses; //using linked-list for courses
};

//define a grades structure
struct grades {
    struct list* students; // using linked-list for students
};

//helper function to destroy a course
static void destroy_course(void* element) {
    if (!element) return;

    struct course* c = (struct course*)element;
    free(c->name); // freeing course name
    free(c); //freeing course structure
}

//helper function to clone a course
static int clone_course(void* element, void** output) {

    if (!element || !output)
        return -1;

    struct course* src = (struct course*)element;
    struct course* dst = (struct course*)malloc(sizeof(struct course));
    if (!dst) return -1;

    dst->name = malloc(strlen(src->name) + 1);
    if (dst->name) {
        strcpy(dst->name, src->name);
    }
    else { // Handle allocation failure 
        free(dst);
        return -1;
    }

    dst->grade = src->grade;

    *output = dst; //setting output to point to the new course

    //destroy_course((void*)dst);
    return 0;
}

//helper function to destroy a student
static void destroy_student(void* element) {
    if (!element) return;

    struct student* s = (struct student*)element;
    free(s->name);

    //list_destroy(s->courses); //destroying the list of courses


    list_destroy(s->courses);
    free(s); //freeing all the student structure
}

//helper function to clone a student
static int clone_student(void* element, void** output) {
    if (!element || !output) return -1;

    struct student* src = (struct student*)element;
    struct student* dst = (struct student*)malloc(sizeof(struct student));
    if (!dst) return -1;

    dst->name = malloc(strlen(src->name) + 1); // +1 for the null terminator 
    if (dst->name) {
        strcpy(dst->name, src->name);
    }
    else {
        free(dst);
        return -1;
    }

    dst->id = src->id;
    dst->courses = list_init(clone_course, destroy_course); /*initializing list of courses*/
    if (!dst->courses) {
        free(dst->name);
        free(dst);
        return -1;
    }

    //actual cloning the courses
    struct iterator* it = list_begin(src->courses);

    while (it) {

        struct course* src_course = list_get(it);
        struct course* dst_course = NULL;

        if (clone_course(src_course, (void**)&dst_course) != 0) {
            list_destroy(dst->courses);
            free(dst->name);
            free(dst);
            return -1;
        }

        int res = list_push_back(dst->courses, dst_course); /*adding cloned course to the new student's list*/

        if (res != 0) {
            return -1;
        }
        free(dst_course->name);
        free(dst_course);

        it = list_next(it);
    }
    //destroy_student((void*)dst);
    *output = dst; //setting the output to point to the new student
    return 0;
}



struct grades* grades_init() {
    struct grades* new_grades = (struct grades*)malloc(sizeof(struct grades));
    if (!new_grades) return NULL;

    /*initialize student list*/
    new_grades->students = list_init(clone_student, destroy_student);
    if (!new_grades->students) {
        free(new_grades);
        return NULL;
    }

    return new_grades; //return pointer to new grades structure
}

void grades_destroy(struct grades* grades) {
    if (!grades) return;
    if (grades->students) {
        list_destroy(grades->students);
    }
    free(grades);
}

int grades_add_student(struct grades* grades, const char* name, int id) {
    if (!grades || !name) return -1;

    //check if student with this ID already exists
    struct iterator* it = list_begin(grades->students);
    while (it) {
        struct student* s = list_get(it);
        if (s->id == id) {
            return -1;
        }
        it = list_next(it);
    }

    // creating and adding the new student
    struct student new_student;// = (struct student*)malloc(sizeof(struct student));
    //if (!new_student) return -1;

    //new_student->name = malloc(strlen(name) + 1);  
    //if (new_student->name) {
    //    strcpy(new_student->name, name);
    //}
    //else {
    //    free(new_student);
    //    return -1;
    //}
    new_student.name = (char*)name;
    new_student.id = id;
    new_student.courses = list_init(clone_course, destroy_course);
    if (!&new_student.courses) {
        //free(new_student.name);
        //free(&new_student);
        return -1;
    }
    int res = list_push_back(grades->students, &new_student);
    if (res != 0) {
        return -1;
    }
    free(new_student.courses);
    //list_destroy(new_student.courses);
    //free(new_student.name);
    //free(&new_student);
    return 0;
}

int grades_add_grade(struct grades* grades, const char* name, int id, int grade) {

    if (!grades || !name || grade < 0 || grade > 100)
        return -1;

    //finding the students
    struct iterator* it = list_begin(grades->students);
    while (it) {
        struct student* s = list_get(it);
        if (s->id == id) {
            //checking if course already exists
            struct iterator* course_it = list_begin(s->courses);
            while (course_it) {
                struct course* c = list_get(course_it);
                if (strcmp(c->name, name) == 0) {
                    return -1; //course already exists
                }
                course_it = list_next(course_it);
            }

            //creating and adding the new course
            struct course* new_course = (struct course*)malloc(sizeof(struct course));
            if (!new_course) {
                return -1;
            }

            new_course->name = malloc(strlen(name) + 1); // +1 for the null terminator 
            if (new_course->name) {
                strcpy(new_course->name, name);
            }
            else {
                free(new_course);
                return -1;
            }

            new_course->grade = grade;
            int res = list_push_back(s->courses, new_course); //adding the course to the courses list of the specific student

            if (res != 0) {
                return -1;
            }
            free(new_course->name);
            free(new_course);
            return 0;
        }
        it = list_next(it);
    }
    return -1; //the student wasn't found
}

//calculating the average grade of the student with "id" in "grades"
float grades_calc_avg(struct grades* grades, int id, char** out) {
    if (!grades || !out) return -1;

    //finding the student
    struct iterator* it = list_begin(grades->students);
    while (it) {
        struct student* s = list_get(it);
        if (s->id == id) {
            *out = malloc(strlen(s->name) + 1); // +1 for the null terminator 
            if (*out) {
                strcpy(*out, s->name);
            }
            else {
                return -1;
            }

            //calculating the avg
            struct iterator* course_it = list_begin(s->courses);
            int total_grades = 0, num_courses = 0;
            while (course_it) {
                struct course* c = list_get(course_it);
                total_grades += c->grade;
                num_courses++;
                course_it = list_next(course_it);
            }
            return num_courses ? (float)total_grades / num_courses : 0.0;
        }
        it = list_next(it);
    }

    *out = NULL;
    return -1; // student not found
}

int grades_print_student(struct grades* grades, int id) {
    if (!grades) return -1;

    //finding the student
    struct iterator* it = list_begin(grades->students);
    while (it) {
        struct student* s = list_get(it);
        if (s->id == id) {
            printf("%s %d:", s->name, s->id);
            struct iterator* course_it = list_begin(s->courses);
            while (course_it) {
                struct course* c = list_get(course_it);
                printf(" %s %d", c->name, c->grade);
                course_it = list_next(course_it);
                if (course_it) printf(",");
            }
            printf("\n");
            return 0;
        }
        it = list_next(it);
    }
    return -1;
}

int grades_print_all(struct grades* grades) {
    if (!grades) return -1;

    struct iterator* it = list_begin(grades->students);
    while (it) {
        struct student* s = list_get(it);
        if (grades_print_student(grades, s->id) != 0) { //printing failed
            return -1;
        }
        it = list_next(it);
    }
    return 0;
}
