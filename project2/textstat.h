#ifndef TEXTSTAT_H
#define TEXTSTAT_H

static const int MAX_LINE_LEN = 1024;
static const int MAX_WORDS = 1000;
static const int MAX_WORD_LEN = 32;
static const int ALPHABET_SIZE = 26;

// Prints usage instructions for the textstat command-line tool.
// Parameters: prog_name - name of the executable from argv[0].
// Returns: nothing.
void print_usage(const char *prog_name);

// Converts an ASCII character to lowercase without using standard cctype helpers.
// Parameters: c - input character.
// Returns: lowercase character if c is 'A'-'Z', otherwise c unchanged.
char to_lower_char(char c);

// Converts a C-string to lowercase in place.
// Parameters: str - null-terminated character array to convert.
// Returns: nothing.
void to_lower_str(char *str);

// Counts total characters, words, and lines in the target file.
// Parameters: filename - path to the input text file.
// Returns: 0 on success, non-zero if file cannot be opened.
int count_stats(const char *filename);

// Finds and prints lines containing a target word along with line numbers and offsets.
// Parameters: filename - path to the input text file, target - word to search for.
// Returns: 0 on success, non-zero if file cannot be opened.
int find_word_in_file(const char *filename, const char *target);

// Prints the top N most frequent words in the file using custom sorting.
// Parameters: filename - path to the input text file, top_n - number of top words (1..50).
// Returns: 0 on success, non-zero if file cannot be opened.
int print_top_words(const char *filename, int top_n);

// Replaces occurrences of an old word with a new word and prints lines to stdout.
// Parameters: filename - path to the input text file, old_word - word to replace,
//             new_word - replacement word.
// Returns: 0 on success, non-zero if file cannot be opened.
int replace_and_print(const char *filename, const char *old_word, const char *new_word);

// Builds and prints a horizontal '*' histogram of letter frequencies (A-Z / a-z).
// Parameters: filename - path to the input text file.
// Returns: 0 on success, non-zero if file cannot be opened.
int print_letter_histogram(const char *filename);

#endif
