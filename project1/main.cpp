#include <cstdio>
#include "analyzer.h"

// Clears extra characters from stdin until newline or EOF.
// Parameters: none.
// Returns: nothing.
static void clearInputBuffer() {
    int ch = 0;
    while ((ch = std::getchar()) != '\n' && ch != EOF) {
    }
}

// Runs the main menu loop for the Number Analyzer and Bit Calculator program.
// Parameters: none.
// Returns: 0 when the program exits normally.
int main() {
    int choice = -1;

    do {
        std::printf("=== Number Analyzer and Bit Calculator ===\n");
        std::printf("1. Type size table\n");
        std::printf("2. Number analysis\n");
        std::printf("3. Base converter\n");
        std::printf("4. Bit operations\n");
        std::printf("5. Overflow experiment\n");
        std::printf("6. Integer division and type conversion\n");
        std::printf("0. Exit\n");
        std::printf("Choice: ");

        if (std::scanf("%d", &choice) != 1) {
            std::printf("Invalid input! Please enter a number.\n\n");
            clearInputBuffer();
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                printTypeSizeTable();
                break;

            case 2: {
                int num = 0;
                std::printf("Enter an integer: ");
                if (std::scanf("%d", &num) != 1) {
                    std::printf("Invalid integer input!\n\n");
                    clearInputBuffer();
                } else {
                    analyzeNumber(num);
                }
                break;
            }

            case 3: {
                int rawNum = 0;
                std::printf("Enter a positive integer: ");
                if (std::scanf("%d", &rawNum) != 1) {
                    std::printf("Invalid integer input!\n\n");
                    clearInputBuffer();
                } else if (rawNum <= 0) {
                    std::printf("Please enter a positive integer greater than 0.\n\n");
                } else {
                    convertBase(static_cast<unsigned int>(rawNum));
                }
                break;
            }

            case 4: {
                unsigned int valA = 0U;
                unsigned int valB = 0U;
                int pos = 0;
                int op = 0;

                std::printf("Enter first unsigned integer (a): ");
                if (std::scanf("%u", &valA) != 1) {
                    std::printf("Invalid unsigned integer input!\n\n");
                    clearInputBuffer();
                    break;
                }

                std::printf("Enter second unsigned integer (b): ");
                if (std::scanf("%u", &valB) != 1) {
                    std::printf("Invalid unsigned integer input!\n\n");
                    clearInputBuffer();
                    break;
                }

                std::printf("Enter bit position (0-31): ");
                if (std::scanf("%d", &pos) != 1) {
                    std::printf("Invalid bit position input!\n\n");
                    clearInputBuffer();
                    break;
                }

                std::printf("Operation (1: Set, 2: Clear, 3: Toggle, 4: Check): ");
                if (std::scanf("%d", &op) != 1) {
                    std::printf("Invalid operation input!\n\n");
                    clearInputBuffer();
                    break;
                }

                performBitOperation(valA, valB, pos, op);
                break;
            }

            case 5:
                runOverflowExperiment();
                break;

            case 6:
                testIntegerDivisionAndConversion();
                break;

            case 0:
                std::printf("Exiting program...\n");
                break;

            default:
                std::printf("Invalid choice! Please select between 0 and 6.\n\n");
                break;
        }

    } while (choice != 0);

    return 0;
}
