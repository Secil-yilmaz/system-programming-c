#include "textstat.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Parses command-line arguments and dispatches the requested text analysis operation.
// Parameters: argc - argument count, argv - argument vector.
// Returns: 0 on success, 1 on invalid usage or file error.
int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const char *filename = argv[1];

    if (argc == 2) {
        return count_stats(filename);
    }

    if (std::strcmp(argv[2], "-c") == 0) {
        if (argc != 3) {
            print_usage(argv[0]);
            return 1;
        }
        return count_stats(filename);
    }

    if (std::strcmp(argv[2], "-f") == 0) {
        if (argc != 4) {
            print_usage(argv[0]);
            return 1;
        }
        return find_word_in_file(filename, argv[3]);
    }

    if (std::strcmp(argv[2], "-t") == 0) {
        if (argc != 4) {
            print_usage(argv[0]);
            return 1;
        }
        int top_n = std::atoi(argv[3]);
        if (top_n < 1 || top_n > 50) {
            std::fprintf(stderr, "Error: -t N must be between 1 and 50.\n");
            print_usage(argv[0]);
            return 1;
        }
        return print_top_words(filename, top_n);
    }

    if (std::strcmp(argv[2], "-r") == 0) {
        if (argc != 5) {
            print_usage(argv[0]);
            return 1;
        }
        return replace_and_print(filename, argv[3], argv[4]);
    }

    if (std::strcmp(argv[2], "-h") == 0) {
        if (argc != 3) {
            print_usage(argv[0]);
            return 1;
        }
        return print_letter_histogram(filename);
    }

    print_usage(argv[0]);
    return 1;
}
