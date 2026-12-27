#include "textstat.h"
#include <cstdio>
#include <cstring>

// Checks whether a character is treated as a word separator.
// Parameters: c - character to inspect.
// Returns: 1 if separator, 0 otherwise.
static int is_separator(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    if (uc <= 32U) {
        return 1;
    }
    if (std::strchr(".,!?;:\"'()[]{}<>/\\|-_=+*&^%$#@~`", c) != nullptr) {
        return 1;
    }
    return 0;
}

// Prints usage instructions for the textstat command-line tool.
// Parameters: prog_name - name of the executable from argv[0].
// Returns: nothing.
void print_usage(const char *prog_name) {
    const char *name = (prog_name != nullptr && prog_name[0] != '\0') ? prog_name : "./textstat";
    std::fprintf(stderr,
                 "Usage:\n"
                 "  %s <file>\n"
                 "  %s <file> -c\n"
                 "  %s <file> -f <word>\n"
                 "  %s <file> -t <N>        (1 <= N <= 50)\n"
                 "  %s <file> -r <old> <new>\n"
                 "  %s <file> -h\n",
                 name, name, name, name, name, name);
}

// Converts an ASCII character to lowercase without using standard cctype helpers.
// Parameters: c - input character.
// Returns: lowercase character if c is 'A'-'Z', otherwise c unchanged.
char to_lower_char(char c) {
    if (c >= 'A' && c <= 'Z') {
        return static_cast<char>(c + ('a' - 'A'));
    }
    return c;
}

// Converts a C-string to lowercase in place.
// Parameters: str - null-terminated character array to convert.
// Returns: nothing.
void to_lower_str(char *str) {
    if (str == nullptr) {
        return;
    }
    for (int i = 0; str[i] != '\0'; ++i) {
        str[i] = to_lower_char(str[i]);
    }
}

// Counts total characters, words, and lines in the target file.
// Parameters: filename - path to the input text file.
// Returns: 0 on success, non-zero if file cannot be opened.
int count_stats(const char *filename) {
    FILE *fp = std::fopen(filename, "r");
    if (fp == nullptr) {
        std::fprintf(stderr, "Error: cannot open file '%s'\n", filename);
        return 1;
    }

    char line[MAX_LINE_LEN];
    long lines = 0;
    long words = 0;
    long chars = 0;

    while (std::fgets(line, MAX_LINE_LEN, fp) != nullptr) {
        lines++;
        int in_word = 0;
        for (int i = 0; line[i] != '\0'; ++i) {
            chars++;
            if (is_separator(line[i])) {
                in_word = 0;
            } else if (!in_word) {
                in_word = 1;
                words++;
            }
        }
    }

    std::fclose(fp);
    std::printf("Lines: %ld Words: %ld Characters: %ld\n", lines, words, chars);
    return 0;
}

// Finds and prints lines containing a target word along with line numbers and offsets.
// Parameters: filename - path to the input text file, target - word to search for.
// Returns: 0 on success, non-zero if file cannot be opened.
int find_word_in_file(const char *filename, const char *target) {
    FILE *fp = std::fopen(filename, "r");
    if (fp == nullptr) {
        std::fprintf(stderr, "Error: cannot open file '%s'\n", filename);
        return 1;
    }

    char lower_target[MAX_WORD_LEN];
    std::strncpy(lower_target, target, MAX_WORD_LEN - 1);
    lower_target[MAX_WORD_LEN - 1] = '\0';
    to_lower_str(lower_target);

    char line[MAX_LINE_LEN];
    char lower_line[MAX_LINE_LEN];
    long line_num = 0;

    while (std::fgets(line, MAX_LINE_LEN, fp) != nullptr) {
        line_num++;
        std::strncpy(lower_line, line, MAX_LINE_LEN - 1);
        lower_line[MAX_LINE_LEN - 1] = '\0';
        to_lower_str(lower_line);

        const char *pos = std::strstr(lower_line, lower_target);
        if (pos != nullptr) {
            long offset = static_cast<long>(pos - lower_line);
            char clean_line[MAX_LINE_LEN];
            std::strncpy(clean_line, line, MAX_LINE_LEN - 1);
            clean_line[MAX_LINE_LEN - 1] = '\0';
            std::size_t len = std::strlen(clean_line);
            if (len > 0 && clean_line[len - 1] == '\n') {
                clean_line[len - 1] = '\0';
            }
            std::printf("Line %ld (pos %ld): %s\n", line_num, offset, clean_line);
        }
    }

    std::fclose(fp);
    return 0;
}

// Sorts words by descending frequency (and alphabetically on ties) using insertion sort.
// Parameters: words - 2D array of words, counts - parallel frequency array, n - word count.
// Returns: nothing.
static void sort_words_by_freq(char words[][MAX_WORD_LEN], int counts[], int n) {
    for (int i = 1; i < n; ++i) {
        char key_word[MAX_WORD_LEN];
        std::strcpy(key_word, words[i]);
        int key_count = counts[i];

        int j = i - 1;
        while (j >= 0) {
            int should_swap = 0;
            if (counts[j] < key_count) {
                should_swap = 1;
            } else if (counts[j] == key_count && std::strcmp(words[j], key_word) > 0) {
                should_swap = 1;
            }

            if (!should_swap) {
                break;
            }

            std::strcpy(words[j + 1], words[j]);
            counts[j + 1] = counts[j];
            j--;
        }

        std::strcpy(words[j + 1], key_word);
        counts[j + 1] = key_count;
    }
}

// Prints the top N most frequent words in the file using custom sorting.
// Parameters: filename - path to the input text file, top_n - number of top words (1..50).
// Returns: 0 on success, non-zero if file cannot be opened.
int print_top_words(const char *filename, int top_n) {
    FILE *fp = std::fopen(filename, "r");
    if (fp == nullptr) {
        std::fprintf(stderr, "Error: cannot open file '%s'\n", filename);
        return 1;
    }

    char words[MAX_WORDS][MAX_WORD_LEN];
    int counts[MAX_WORDS];
    int unique_count = 0;
    int warned_full = 0;

    for (int i = 0; i < MAX_WORDS; ++i) {
        words[i][0] = '\0';
        counts[i] = 0;
    }

    char line[MAX_LINE_LEN];
    while (std::fgets(line, MAX_LINE_LEN, fp) != nullptr) {
        int i = 0;
        while (line[i] != '\0') {
            while (line[i] != '\0' && is_separator(line[i])) {
                i++;
            }
            if (line[i] == '\0') {
                break;
            }

            char current[MAX_WORD_LEN];
            int wlen = 0;
            while (line[i] != '\0' && !is_separator(line[i])) {
                if (wlen < MAX_WORD_LEN - 1) {
                    current[wlen++] = to_lower_char(line[i]);
                }
                i++;
            }
            current[wlen] = '\0';

            if (wlen == 0) {
                continue;
            }

            int found_idx = -1;
            for (int k = 0; k < unique_count; ++k) {
                if (std::strcmp(words[k], current) == 0) {
                    found_idx = k;
                    break;
                }
            }

            if (found_idx >= 0) {
                counts[found_idx]++;
            } else if (unique_count < MAX_WORDS) {
                std::strcpy(words[unique_count], current);
                counts[unique_count] = 1;
                unique_count++;
            } else if (!warned_full) {
                std::fprintf(stderr, "Warning: word table capacity (%d) reached; extra distinct words ignored.\n",
                             MAX_WORDS);
                warned_full = 1;
            }
        }
    }

    std::fclose(fp);

    sort_words_by_freq(words, counts, unique_count);

    int limit = top_n;
    if (limit > unique_count) {
        limit = unique_count;
    }

    for (int idx = 0; idx < limit; ++idx) {
        std::printf("%d. %s\n%d\n", idx + 1, words[idx], counts[idx]);
    }

    return 0;
}

// Replaces occurrences of an old word with a new word and prints lines to stdout.
// Parameters: filename - path to the input text file, old_word - word to replace,
//             new_word - replacement word.
// Returns: 0 on success, non-zero if file cannot be opened.
int replace_and_print(const char *filename, const char *old_word, const char *new_word) {
    FILE *fp = std::fopen(filename, "r");
    if (fp == nullptr) {
        std::fprintf(stderr, "Error: cannot open file '%s'\n", filename);
        return 1;
    }

    std::size_t old_len = std::strlen(old_word);
    if (old_len == 0) {
        std::fprintf(stderr, "Error: old word cannot be empty.\n");
        std::fclose(fp);
        return 1;
    }

    char line[MAX_LINE_LEN];
    char out_line[MAX_LINE_LEN];

    while (std::fgets(line, MAX_LINE_LEN, fp) != nullptr) {
        std::size_t out_pos = 0;
        std::size_t i = 0;
        std::size_t line_len = std::strlen(line);

        while (i < line_len) {
            if (i + old_len <= line_len && std::strncmp(&line[i], old_word, old_len) == 0) {
                std::size_t new_len = std::strlen(new_word);
                if (out_pos + new_len < MAX_LINE_LEN - 1) {
                    std::memcpy(&out_line[out_pos], new_word, new_len);
                    out_pos += new_len;
                }
                i += old_len;
            } else {
                if (out_pos < MAX_LINE_LEN - 1) {
                    out_line[out_pos++] = line[i];
                }
                i++;
            }
        }

        out_line[out_pos] = '\0';
        std::printf("%s", out_line);
    }

    std::fclose(fp);
    return 0;
}

// Builds and prints a horizontal '*' histogram of letter frequencies (A-Z / a-z).
// Parameters: filename - path to the input text file.
// Returns: 0 on success, non-zero if file cannot be opened.
int print_letter_histogram(const char *filename) {
    FILE *fp = std::fopen(filename, "r");
    if (fp == nullptr) {
        std::fprintf(stderr, "Error: cannot open file '%s'\n", filename);
        return 1;
    }

    int letter_counts[ALPHABET_SIZE];
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        letter_counts[i] = 0;
    }

    char line[MAX_LINE_LEN];
    while (std::fgets(line, MAX_LINE_LEN, fp) != nullptr) {
        for (int i = 0; line[i] != '\0'; ++i) {
            char lc = to_lower_char(line[i]);
            if (lc >= 'a' && lc <= 'z') {
                letter_counts[lc - 'a']++;
            }
        }
    }

    std::fclose(fp);

    static const int MAX_STARS = 100;
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        char hist_line[MAX_LINE_LEN];
        char stars[MAX_STARS + 1];
        int star_count = letter_counts[i];
        if (star_count > MAX_STARS) {
            star_count = MAX_STARS;
        }

        for (int s = 0; s < star_count; ++s) {
            stars[s] = '*';
        }
        stars[star_count] = '\0';

        std::snprintf(hist_line, sizeof(hist_line), "%c (%4d): %s",
                      static_cast<char>('a' + i), letter_counts[i], stars);
        std::printf("%s\n", hist_line);
    }

    return 0;
}
