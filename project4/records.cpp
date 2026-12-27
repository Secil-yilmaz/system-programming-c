#include "records.h"
#include <cmath>
#include <cstdio>
#include <cstring>

// Clears remaining characters on the current stdin line up to newline or EOF.
// Parameters: none.
// Returns: nothing.
static void clear_stdin_line(void) {
    int ch = 0;
    while ((ch = std::getchar()) != '\n' && ch != EOF) {
    }
}

// Reads a single integer from stdin with validation and retry on non-numeric input.
// Parameters: prompt - message shown to user; out_val - destination pointer.
// Returns: 1 on valid read, 0 on EOF.
static int read_int_safe(const char *prompt, int *out_val) {
    while (1) {
        std::printf("%s", prompt);
        int rc = std::scanf("%d", out_val);
        if (rc == 1) {
            clear_stdin_line();
            return 1;
        }
        if (rc == EOF) {
            return 0;
        }
        std::printf("Invalid input. Please enter an integer.\n");
        clear_stdin_line();
    }
}

// Reads a single float from stdin with validation and retry on non-numeric input.
// Parameters: prompt - message shown to user; out_val - destination pointer.
// Returns: 1 on valid read, 0 on EOF.
static int read_float_safe(const char *prompt, float *out_val) {
    while (1) {
        std::printf("%s", prompt);
        int rc = std::scanf("%f", out_val);
        if (rc == 1) {
            clear_stdin_line();
            return 1;
        }
        if (rc == EOF) {
            return 0;
        }
        std::printf("Invalid input. Please enter a numeric value.\n");
        clear_stdin_line();
    }
}

// Reads a bounded word/token from stdin using size-checked scanf format.
// Parameters: prompt - message shown to user; buf - destination char array; buf_size - buffer size.
// Returns: 1 on success, 0 on EOF.
static int read_word_safe(const char *prompt, char *buf, std::size_t buf_size) {
    if (buf == nullptr || buf_size < 2) {
        return 0;
    }
    char fmt[32];
    std::snprintf(fmt, sizeof(fmt), "%%%zus", static_cast<unsigned long>(buf_size - 1));
    while (1) {
        std::printf("%s", prompt);
        int rc = std::scanf(fmt, buf);
        if (rc == 1) {
            clear_stdin_line();
            return 1;
        }
        if (rc == EOF) {
            return 0;
        }
        clear_stdin_line();
    }
}

// Finds index of a student with the given ID in course->list.
// Parameters: course - pointer to Course structure; id - student ID to locate.
// Returns: non-negative index if found, -1 otherwise.
static int find_student_index(const Course *course, int id) {
    if (course == nullptr) {
        return -1;
    }
    for (int i = 0; i < course->count; ++i) {
        if (course->list[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Compares two birth dates chronologically.
// Parameters: a - first date; b - second date.
// Returns: negative if a is earlier (older), positive if a is later (younger), 0 if equal.
int compare_dates(Date a, Date b) {
    if (a.year != b.year) {
        return (a.year < b.year) ? -1 : 1;
    }
    if (a.month != b.month) {
        return (a.month < b.month) ? -1 : 1;
    }
    if (a.day != b.day) {
        return (a.day < b.day) ? -1 : 1;
    }
    return 0;
}

// Computes weighted average and assigns letter grade for a student in place.
// Parameters: s - pointer to Student record to update.
// Returns: nothing.
void compute_grade_and_letter(Student *s) {
    if (s == nullptr) {
        return;
    }
    // Weights: midterm1 20%, midterm2 20%, hw1 10%, hw2 10%, final 40%
    const float weights[NUM_GRADES] = {0.20f, 0.20f, 0.10f, 0.10f, 0.40f};
    float weighted_sum = 0.0f;
    for (int i = 0; i < NUM_GRADES; ++i) {
        weighted_sum += s->grades[i] * weights[i];
    }
    s->average = weighted_sum;

    if (s->average >= 90.0f) {
        std::strcpy(s->letter, "AA");
    } else if (s->average >= 85.0f) {
        std::strcpy(s->letter, "BA");
    } else if (s->average >= 80.0f) {
        std::strcpy(s->letter, "BB");
    } else if (s->average >= 75.0f) {
        std::strcpy(s->letter, "CB");
    } else if (s->average >= 70.0f) {
        std::strcpy(s->letter, "CC");
    } else if (s->average >= 60.0f) {
        std::strcpy(s->letter, "DC");
    } else if (s->average >= 50.0f) {
        std::strcpy(s->letter, "DD");
    } else {
        std::strcpy(s->letter, "FF");
    }
}

// Prints a single student record by value without modifying it.
// Parameters: s - Student structure passed by value.
// Returns: nothing.
void print_student(Student s) {
    std::printf("ID: %d | Name: %s %s | Birth: %02d/%02d/%04d | Avg: %.2f | Letter: %s\n",
                s.id, s.name, s.surname, s.birth.day, s.birth.month, s.birth.year,
                static_cast<double>(s.average), s.letter);
}

// Updates a student's grades and recomputes average and letter grade via pointer.
// Parameters: s - pointer to Student record; new_grades - array of 5 float grades.
// Returns: nothing.
void update_grades(Student *s, const float new_grades[NUM_GRADES]) {
    if (s == nullptr || new_grades == nullptr) {
        return;
    }
    for (int i = 0; i < NUM_GRADES; ++i) {
        s->grades[i] = new_grades[i];
    }
    compute_grade_and_letter(s);
}

// Preloads at least three initial students using structure initializer lists.
// Parameters: course - pointer to Course structure to initialize.
// Returns: nothing.
void preload_students(Course *course) {
    if (course == nullptr) {
        return;
    }
    std::strcpy(course->code, "COMP205");
    course->count = 0;

    Student s1 = {101, "Ali", "Yilmaz", {15, 5, 2005}, {80.0f, 85.0f, 90.0f, 75.0f, 88.0f}, 0.0f, ""};
    Student s2 = {102, "Zeynep", "Kaya", {22, 11, 2004}, {92.0f, 88.0f, 95.0f, 90.0f, 91.0f}, 0.0f, ""};
    Student s3 = {103, "Emre", "Demir", {3, 2, 2006}, {65.0f, 70.0f, 80.0f, 60.0f, 72.0f}, 0.0f, ""};

    compute_grade_and_letter(&s1);
    compute_grade_and_letter(&s2);
    compute_grade_and_letter(&s3);

    add_student(course, s1);
    add_student(course, s2);
    add_student(course, s3);
}

// Adds a new student if ID is unique and capacity is not exceeded.
// Parameters: course - pointer to Course structure; s - Student record to add.
// Returns: 1 on success, 0 on duplicate ID or full capacity.
int add_student(Course *course, Student s) {
    if (course == nullptr) {
        return 0;
    }
    if (course->count >= MAX_STUDENTS) {
        std::printf("Warning: course capacity (%d) is full. Cannot add student.\n", MAX_STUDENTS);
        return 0;
    }
    if (find_student_index(course, s.id) != -1) {
        std::printf("Warning: student with ID %d already exists.\n", s.id);
        return 0;
    }
    compute_grade_and_letter(&s);
    course->list[course->count] = s;
    course->count++;
    return 1;
}

// Deletes a student by ID, shifting remaining entries.
// Parameters: course - pointer to Course structure; id - target student ID.
// Returns: 1 if deleted, 0 if not found.
int delete_student_by_id(Course *course, int id) {
    if (course == nullptr) {
        return 0;
    }
    int idx = find_student_index(course, id);
    if (idx == -1) {
        std::printf("Student with ID %d not found.\n", id);
        return 0;
    }
    for (int i = idx; i < course->count - 1; ++i) {
        course->list[i] = course->list[i + 1];
    }
    course->count--;
    std::printf("Student with ID %d deleted.\n", id);
    return 1;
}

// Updates name, surname, birth date, or grades of a student searched by ID.
// Parameters: course - pointer to Course structure; id - target student ID.
// Returns: 1 if updated, 0 if not found.
int update_student_by_id(Course *course, int id) {
    if (course == nullptr) {
        return 0;
    }
    int idx = find_student_index(course, id);
    if (idx == -1) {
        std::printf("Student with ID %d not found.\n", id);
        return 0;
    }

    Student *target = &course->list[idx];
    read_word_safe("New first name: ", target->name, sizeof(target->name));
    read_word_safe("New surname: ", target->surname, sizeof(target->surname));
    read_int_safe("Birth day (1-31): ", &target->birth.day);
    read_int_safe("Birth month (1-12): ", &target->birth.month);
    read_int_safe("Birth year: ", &target->birth.year);

    float g[NUM_GRADES];
    const char *labels[NUM_GRADES] = {
        "Midterm 1: ", "Midterm 2: ", "Homework 1: ", "Homework 2: ", "Final: "
    };
    for (int i = 0; i < NUM_GRADES; ++i) {
        read_float_safe(labels[i], &g[i]);
    }
    update_grades(target, g);
    std::printf("Student updated.\n");
    return 1;
}

// Prints students sorted either by surname ('s') or by average ('a') using = swaps.
// Parameters: course - Course structure passed by value; mode - 's' for surname, 'a' for average.
// Returns: nothing.
void list_students_sorted(Course course, char mode) {
    for (int i = 0; i < course.count - 1; ++i) {
        for (int j = 0; j < course.count - 1 - i; ++j) {
            int swap_needed = 0;
            if (mode == 'a' || mode == 'A') {
                if (course.list[j].average < course.list[j + 1].average) {
                    swap_needed = 1;
                }
            } else {
                if (std::strcmp(course.list[j].surname, course.list[j + 1].surname) > 0) {
                    swap_needed = 1;
                }
            }
            if (swap_needed) {
                Student temp = course.list[j];
                course.list[j] = course.list[j + 1];
                course.list[j + 1] = temp;
            }
        }
    }

    std::printf("\n--- Course %s Student List (%s) ---\n",
                course.code,
                (mode == 'a' || mode == 'A') ? "Sorted by Average" : "Sorted by Surname");
    for (int i = 0; i < course.count; ++i) {
        print_student(course.list[i]);
    }
}

// Computes and prints class average, min/max average, sample std dev, and letter counts.
// Parameters: course - Course structure passed by value.
// Returns: nothing.
void print_statistics(Course course) {
    if (course.count <= 0) {
        std::printf("No students in course %s for statistics.\n", course.code);
        return;
    }

    double sum = 0.0;
    float highest = course.list[0].average;
    float lowest = course.list[0].average;

    int aa = 0, ba = 0, bb = 0, cb = 0, cc = 0, dc = 0, dd = 0, ff = 0;

    for (int i = 0; i < course.count; ++i) {
        float avg = course.list[i].average;
        sum += static_cast<double>(avg);
        if (avg > highest) {
            highest = avg;
        }
        if (avg < lowest) {
            lowest = avg;
        }

        if (std::strcmp(course.list[i].letter, "AA") == 0) aa++;
        else if (std::strcmp(course.list[i].letter, "BA") == 0) ba++;
        else if (std::strcmp(course.list[i].letter, "BB") == 0) bb++;
        else if (std::strcmp(course.list[i].letter, "CB") == 0) cb++;
        else if (std::strcmp(course.list[i].letter, "CC") == 0) cc++;
        else if (std::strcmp(course.list[i].letter, "DC") == 0) dc++;
        else if (std::strcmp(course.list[i].letter, "DD") == 0) dd++;
        else ff++;
    }

    double mean = sum / static_cast<double>(course.count);
    double sq_diff_sum = 0.0;
    for (int i = 0; i < course.count; ++i) {
        double diff = static_cast<double>(course.list[i].average) - mean;
        sq_diff_sum += diff * diff;
    }
    double std_dev = (course.count > 1)
                         ? std::sqrt(sq_diff_sum / static_cast<double>(course.count - 1))
                         : 0.0;

    std::printf("\n--- Statistics for %s ---\n", course.code);
    std::printf("Class Average: %.2f\n", mean);
    std::printf("Highest Grade: %.2f | Lowest Grade: %.2f\n",
                static_cast<double>(highest), static_cast<double>(lowest));
    std::printf("Standard Deviation: %.2f\n", std_dev);
    std::printf("Letter Distribution: AA=%d, BA=%d, BB=%d, CB=%d, CC=%d, DC=%d, DD=%d, FF=%d\n",
                aa, ba, bb, cb, cc, dc, dd, ff);
}

// Finds and prints the youngest and oldest students based on birth date comparison.
// Parameters: course - Course structure passed by value.
// Returns: nothing.
void print_youngest_and_oldest(Course course) {
    if (course.count <= 0) {
        std::printf("No students in course %s.\n", course.code);
        return;
    }

    int oldest_idx = 0;
    int youngest_idx = 0;

    for (int i = 1; i < course.count; ++i) {
        if (compare_dates(course.list[i].birth, course.list[oldest_idx].birth) < 0) {
            oldest_idx = i;
        }
        if (compare_dates(course.list[i].birth, course.list[youngest_idx].birth) > 0) {
            youngest_idx = i;
        }
    }

    std::printf("\n--- Age Extremes (%s) ---\n", course.code);
    std::printf("Oldest:   ");
    print_student(course.list[oldest_idx]);
    std::printf("Youngest: ");
    print_student(course.list[youngest_idx]);
}

// Saves course student records to a text file using fprintf.
// Parameters: course - Course structure passed by value; filename - output text file path.
// Returns: 1 on success, 0 on failure.
int save_to_file(Course course, const char *filename) {
    FILE *fp = std::fopen(filename, "w");
    if (fp == nullptr) {
        std::printf("Error: could not open '%s' for writing.\n", filename);
        return 0;
    }

    std::fprintf(fp, "%s %d\n", course.code, course.count);
    for (int i = 0; i < course.count; ++i) {
        const Student *s = &course.list[i];
        std::fprintf(fp, "%d %s %s %d %d %d %.2f %.2f %.2f %.2f %.2f %.2f %s\n",
                     s->id, s->name, s->surname,
                     s->birth.day, s->birth.month, s->birth.year,
                     static_cast<double>(s->grades[0]),
                     static_cast<double>(s->grades[1]),
                     static_cast<double>(s->grades[2]),
                     static_cast<double>(s->grades[3]),
                     static_cast<double>(s->grades[4]),
                     static_cast<double>(s->average),
                     s->letter);
    }

    std::fclose(fp);
    std::printf("Saved %d records to '%s'.\n", course.count, filename);
    return 1;
}

// Loads course student records from a text file using fscanf.
// Parameters: course - pointer to Course structure; filename - input text file path.
// Returns: 1 on success, 0 on failure.
int load_from_file(Course *course, const char *filename) {
    if (course == nullptr) {
        return 0;
    }
    FILE *fp = std::fopen(filename, "r");
    if (fp == nullptr) {
        std::printf("Error: could not open '%s' for reading.\n", filename);
        return 0;
    }

    char code_buf[CODE_LEN];
    int count_val = 0;
    if (std::fscanf(fp, "%9s %d", code_buf, &count_val) != 2) {
        std::printf("Error: invalid header in '%s'.\n", filename);
        std::fclose(fp);
        return 0;
    }
    if (count_val < 0 || count_val > MAX_STUDENTS) {
        std::printf("Error: invalid student count (%d) in '%s'.\n", count_val, filename);
        std::fclose(fp);
        return 0;
    }

    Course loaded;
    std::strcpy(loaded.code, code_buf);
    loaded.count = 0;

    for (int i = 0; i < count_val; ++i) {
        Student s;
        int rc = std::fscanf(fp, "%d %39s %39s %d %d %d %f %f %f %f %f %f %2s",
                             &s.id, s.name, s.surname,
                             &s.birth.day, &s.birth.month, &s.birth.year,
                             &s.grades[0], &s.grades[1], &s.grades[2],
                             &s.grades[3], &s.grades[4], &s.average, s.letter);
        if (rc != 13) {
            std::printf("Error: malformed record at line %d in '%s'.\n", i + 2, filename);
            std::fclose(fp);
            return 0;
        }
        s.letter[LETTER_LEN - 1] = '\0';
        compute_grade_and_letter(&s);
        loaded.list[loaded.count++] = s;
    }

    std::fclose(fp);
    *course = loaded;
    std::printf("Loaded %d records from '%s'.\n", course->count, filename);
    return 1;
}

// Runs struct copy (= vs memcpy) verification and prints sizeof(Student) and sizeof(Course).
// Parameters: none.
// Returns: nothing.
void run_struct_copy_and_sizeof_tests(void) {
    Student original = {201, "Deniz", "Acar", {10, 8, 2005}, {85.0f, 90.0f, 80.0f, 85.0f, 90.0f}, 0.0f, ""};
    compute_grade_and_letter(&original);

    Student copy_assign = original;
    Student copy_memcpy;
    std::memcpy(&copy_memcpy, &original, sizeof(Student));

    int equal_assign = (copy_assign.id == original.id &&
                        std::strcmp(copy_assign.name, original.name) == 0 &&
                        std::strcmp(copy_assign.surname, original.surname) == 0 &&
                        compare_dates(copy_assign.birth, original.birth) == 0 &&
                        std::fabs(copy_assign.average - original.average) < 0.001f &&
                        std::strcmp(copy_assign.letter, original.letter) == 0);

    int equal_memcpy = (copy_memcpy.id == original.id &&
                        std::strcmp(copy_memcpy.name, original.name) == 0 &&
                        std::strcmp(copy_memcpy.surname, original.surname) == 0 &&
                        compare_dates(copy_memcpy.birth, original.birth) == 0 &&
                        std::fabs(copy_memcpy.average - original.average) < 0.001f &&
                        std::strcmp(copy_memcpy.letter, original.letter) == 0);

    std::printf("\n--- Struct Copy (= vs memcpy) & Sizeof Check ---\n");
    std::printf("Assignment (=) identical: %s\n", equal_assign ? "YES" : "NO");
    std::printf("memcpy identical:         %s\n", equal_memcpy ? "YES" : "NO");
    std::printf("sizeof(Student): %zu bytes\n", sizeof(Student));
    std::printf("sizeof(Course):  %zu bytes\n", sizeof(Course));
}
