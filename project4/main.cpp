#include "records.h"
#include <cstdio>

static const char *DATA_FILE = "students_data.txt";

// Clears remaining characters on stdin up to newline or EOF.
// Parameters: none.
// Returns: nothing.
static void flush_input_line(void) {
    int ch = 0;
    while ((ch = std::getchar()) != '\n' && ch != EOF) {
    }
}

// Reads an integer from stdin and reprompts on non-integer input.
// Parameters: prompt - label to display; out - pointer to store integer.
// Returns: 1 on success, 0 on EOF.
static int prompt_int(const char *prompt, int *out) {
    while (1) {
        std::printf("%s", prompt);
        int rc = std::scanf("%d", out);
        if (rc == 1) {
            flush_input_line();
            return 1;
        }
        if (rc == EOF) {
            return 0;
        }
        std::printf("Invalid input. Enter a number.\n");
        flush_input_line();
    }
}

// Reads a float from stdin and reprompts on non-numeric input.
// Parameters: prompt - label to display; out - pointer to store float.
// Returns: 1 on success, 0 on EOF.
static int prompt_float(const char *prompt, float *out) {
    while (1) {
        std::printf("%s", prompt);
        int rc = std::scanf("%f", out);
        if (rc == 1) {
            flush_input_line();
            return 1;
        }
        if (rc == EOF) {
            return 0;
        }
        std::printf("Invalid input. Enter a number.\n");
        flush_input_line();
    }
}

// Reads a non-whitespace token into a fixed-size char buffer.
// Parameters: prompt - label to display; buf - target char array; size - array capacity.
// Returns: 1 on success, 0 on EOF.
static int prompt_token(const char *prompt, char *buf, std::size_t size) {
    char fmt[32];
    std::snprintf(fmt, sizeof(fmt), "%%%zus", static_cast<unsigned long>(size - 1));
    while (1) {
        std::printf("%s", prompt);
        int rc = std::scanf(fmt, buf);
        if (rc == 1) {
            flush_input_line();
            return 1;
        }
        if (rc == EOF) {
            return 0;
        }
        flush_input_line();
    }
}

// Displays the interactive menu for managing course records.
// Parameters: none.
// Returns: nothing.
static void print_menu(void) {
    std::printf("\n=== Student Records and Grading System ===\n");
    std::printf("1. Add student\n");
    std::printf("2. Delete or update student (by ID)\n");
    std::printf("3. Enter grades & compute weighted average / letter\n");
    std::printf("4. List students (sorted by surname or average)\n");
    std::printf("5. Statistics\n");
    std::printf("6. Youngest and oldest student (by birth date)\n");
    std::printf("7. Save to / load from file\n");
    std::printf("8. Struct copy (= vs memcpy) & sizeof check\n");
    std::printf("0. Exit (auto-saves to file)\n");
}

// Runs the interactive menu loop and saves records on exit.
// Parameters: none.
// Returns: 0 on normal exit.
int main(void) {
    Course course;
    preload_students(&course);
    load_from_file(&course, DATA_FILE);

    int choice = -1;
    do {
        print_menu();
        if (!prompt_int("Choice: ", &choice)) {
            break;
        }

        switch (choice) {
            case 1: {
                Student s;
                s.average = 0.0f;
                s.letter[0] = '\0';
                if (!prompt_int("Student ID: ", &s.id)) break;
                if (!prompt_token("Name: ", s.name, sizeof(s.name))) break;
                if (!prompt_token("Surname: ", s.surname, sizeof(s.surname))) break;
                if (!prompt_int("Birth day: ", &s.birth.day)) break;
                if (!prompt_int("Birth month: ", &s.birth.month)) break;
                if (!prompt_int("Birth year: ", &s.birth.year)) break;
                for (int i = 0; i < NUM_GRADES; ++i) {
                    s.grades[i] = 0.0f;
                }
                add_student(&course, s);
                break;
            }
            case 2: {
                int action = 0;
                int id = 0;
                if (!prompt_int("1 to Delete, 2 to Update: ", &action)) break;
                if (!prompt_int("Enter Student ID: ", &id)) break;
                if (action == 1) {
                    delete_student_by_id(&course, id);
                } else if (action == 2) {
                    update_student_by_id(&course, id);
                } else {
                    std::printf("Invalid action.\n");
                }
                break;
            }
            case 3: {
                int id = 0;
                if (!prompt_int("Enter Student ID for grade entry: ", &id)) break;
                int found = -1;
                for (int i = 0; i < course.count; ++i) {
                    if (course.list[i].id == id) {
                        found = i;
                        break;
                    }
                }
                if (found == -1) {
                    std::printf("Student with ID %d not found.\n", id);
                    break;
                }
                float g[NUM_GRADES];
                const char *prompts[NUM_GRADES] = {
                    "Midterm 1 (20%): ",
                    "Midterm 2 (20%): ",
                    "Homework 1 (10%): ",
                    "Homework 2 (10%): ",
                    "Final (40%): "
                };
                int ok = 1;
                for (int i = 0; i < NUM_GRADES; ++i) {
                    if (!prompt_float(prompts[i], &g[i])) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    update_grades(&course.list[found], g);
                    print_student(course.list[found]);
                }
                break;
            }
            case 4: {
                char mode_buf[8];
                if (!prompt_token("Sort by (s)urname or (a)verage: ", mode_buf, sizeof(mode_buf))) break;
                list_students_sorted(course, mode_buf[0]);
                break;
            }
            case 5: {
                print_statistics(course);
                break;
            }
            case 6: {
                print_youngest_and_oldest(course);
                break;
            }
            case 7: {
                int sub = 0;
                if (!prompt_int("1 to Save to file, 2 to Load from file: ", &sub)) break;
                if (sub == 1) {
                    save_to_file(course, DATA_FILE);
                } else if (sub == 2) {
                    load_from_file(&course, DATA_FILE);
                } else {
                    std::printf("Invalid option.\n");
                }
                break;
            }
            case 8: {
                run_struct_copy_and_sizeof_tests();
                break;
            }
            case 0: {
                save_to_file(course, DATA_FILE);
                std::printf("Exiting program.\n");
                break;
            }
            default: {
                std::printf("Invalid choice. Please select 0-8.\n");
                break;
            }
        }
    } while (choice != 0);

    return 0;
}
