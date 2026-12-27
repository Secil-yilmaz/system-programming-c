#ifndef ANALYZER_H
#define ANALYZER_H

// Prints a table of C++ data type sizes and min/max limits.
// Parameters: none.
// Returns: nothing.
void printTypeSizeTable();

// Checks parity, sign, prime, perfect, palindrome, and digit info of an integer.
// Parameters: number - integer to analyze.
// Returns: nothing.
void analyzeNumber(int number);

// Converts a positive integer into base 2, base 8, and base 16.
// Parameters: number - positive unsigned integer (> 0).
// Returns: nothing.
void convertBase(unsigned int number);

// Runs bitwise operations (&, |, ^, ~, <<, >>), counts 1 bits, and updates/checks one bit.
// Parameters: firstVal - first unsigned int, secondVal - second unsigned int,
//             bitPos - bit index (0..31), op - 1:Set, 2:Clear, 3:Toggle, 4:Check.
// Returns: nothing.
void performBitOperation(unsigned int firstVal, unsigned int secondVal, int bitPos, int op);

// Shows overflow and underflow wrap-around behavior on integer types.
// Parameters: none.
// Returns: nothing.
void runOverflowExperiment();

// Prints 7/2, 7.0/2, (double)7/2, 7%2, -7/2, and -7%2 with a one-line note each.
// Parameters: none.
// Returns: nothing.
void testIntegerDivisionAndConversion();

#endif
