#ifndef RECORDS_H
#define RECORDS_H

#include <cstddef>

static const int MAX_STUDENTS = 100;
static const int NUM_GRADES = 5;
static const int NAME_LEN = 40;
static const int CODE_LEN = 10;
static const int LETTER_LEN = 3;

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    int id;
    char name[NAME_LEN];
    char surname[NAME_LEN];
    Date birth;
    float grades[NUM_GRADES];
    float average;
    char letter[LETTER_LEN];
} Student;

typedef struct {
    char code[CODE_LEN];
    Student list[MAX_STUDENTS];
    int count;
} Course;

int compare_dates(Date a, Date b);
void compute_grade_and_letter(Student *s);
void print_student(Student s);
void update_grades(Student *s, const float new_grades[NUM_GRADES]);
void preload_students(Course *course);
int add_student(Course *course, Student s);
int delete_student_by_id(Course *course, int id);
int update_student_by_id(Course *course, int id);
void list_students_sorted(Course course, char mode);
void print_statistics(Course course);
void print_youngest_and_oldest(Course course);
int save_to_file(Course course, const char *filename);
int load_from_file(Course *course, const char *filename);
void run_struct_copy_and_sizeof_tests(void);

#endif
