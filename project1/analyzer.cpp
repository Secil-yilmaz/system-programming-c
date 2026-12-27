#include "analyzer.h"
#include <cstdio>
#include <climits>
#include <cfloat>

// Prints a 32-bit unsigned integer in binary form.
// Parameters: val - unsigned integer to print in binary.
// Returns: nothing.
static void printBinary32(unsigned int val) {
    for (int i = 31; i >= 0; --i) {
        unsigned int bit = (val >> i) & 1U;
        std::printf("%u", bit);
        if (i % 4 == 0 && i != 0) {
            std::printf(" ");
        }
    }
}

// Counts how many 1 bits exist in an unsigned integer using a comma operator loop.
// Parameters: val - unsigned integer to inspect.
// Returns: count of 1 bits.
static int countSetBits(unsigned int val) {
    int ones = 0;
    for (int i = 0, setCount = 0; i < 32; ++i) {
        if (((val >> i) & 1U) == 1U) {
            setCount++;
        }
        ones = setCount;
    }
    return ones;
}

// Prints sizes and min/max values for common C++ data types.
// Parameters: none.
// Returns: nothing.
void printTypeSizeTable() {
    std::printf("\n%-12s %-8s %-22s %-22s %-22s\n",
                "Type", "Size(B)", "Signed Min", "Signed Max", "Unsigned Max");
    std::printf("------------------------------------------------------------------------------------------\n");

    std::printf("%-12s %-8zu %-22d %-22d %-22u\n",
                "char", sizeof(char), CHAR_MIN, CHAR_MAX, UCHAR_MAX);

    std::printf("%-12s %-8zu %-22d %-22d %-22u\n",
                "short", sizeof(short), SHRT_MIN, SHRT_MAX, USHRT_MAX);

    std::printf("%-12s %-8zu %-22d %-22d %-22u\n",
                "int", sizeof(int), INT_MIN, INT_MAX, UINT_MAX);

    std::printf("%-12s %-8zu %-22ld %-22ld %-22lu\n",
                "long", sizeof(long), LONG_MIN, LONG_MAX, ULONG_MAX);

    std::printf("%-12s %-8zu %-22lld %-22lld %-22llu\n",
                "long long", sizeof(long long), LLONG_MIN, LLONG_MAX, ULLONG_MAX);

    std::printf("%-12s %-8zu %-22e %-22e %-22s\n",
                "float", sizeof(float), (double)FLT_MIN, (double)FLT_MAX, "N/A");

    std::printf("%-12s %-8zu %-22e %-22e %-22s\n\n",
                "double", sizeof(double), DBL_MIN, DBL_MAX, "N/A");
}

// Analyzes parity, sign, prime, perfect, palindrome, and digit properties of an int.
// Parameters: number - integer to check.
// Returns: nothing.
void analyzeNumber(int number) {
    const char* parity = (number % 2 == 0) ? "Even" : "Odd";

    const char* sign = "Zero";
    if (number > 0) {
        sign = "Positive";
    } else if (number < 0) {
        sign = "Negative";
    }

    unsigned long long absVal = (number < 0)
        ? static_cast<unsigned long long>(-(number + 1)) + 1ULL
        : static_cast<unsigned long long>(number);

    int isPrime = 1;
    if (number < 2) {
        isPrime = 0;
    } else {
        for (unsigned long long d = 2; d * d <= absVal; ++d) {
            if (absVal % d == 0) {
                isPrime = 0;
                break;
            }
        }
    }

    int isPerfect = 0;
    if (number > 1) {
        unsigned long long divisorSum = 1ULL;
        for (unsigned long long d = 2, pairDiv = 0; d * d <= absVal; ++d) {
            if (absVal % d == 0) {
                divisorSum += d;
                pairDiv = absVal / d;
                if (pairDiv != d && pairDiv != absVal) {
                    divisorSum += pairDiv;
                }
            }
        }

        if (divisorSum == absVal) {
            isPerfect = 1;
        }
    }

    unsigned long long temp = absVal;
    unsigned long long reversed = 0ULL;
    int digitCount = 0;
    int digitSum = 0;

    if (temp == 0ULL) {
        digitCount = 1;
        digitSum = 0;
        reversed = 0ULL;
    } else {
        while (temp > 0ULL) {
            int digit = static_cast<int>(temp % 10ULL);
            digitCount++;
            digitSum += digit;
            reversed = reversed * 10ULL + static_cast<unsigned long long>(digit);
            temp /= 10ULL;
        }
    }

    const char* palindrome = (reversed == absVal) ? "Yes" : "No";

    std::printf("\n--- Number Analysis (%d) ---\n", number);
    std::printf("Parity      : %s\n", parity);
    std::printf("Sign        : %s\n", sign);
    std::printf("Prime       : %s\n", isPrime ? "Yes" : "No");
    std::printf("Perfect     : %s\n", isPerfect ? "Yes" : "No");
    std::printf("Palindrome  : %s\n", palindrome);
    std::printf("Digit count : %d\n", digitCount);
    std::printf("Digit sum   : %d\n\n", digitSum);
}

// Converts a positive integer into base 2, base 8, and base 16.
// Parameters: number - positive unsigned integer greater than 0.
// Returns: nothing.
void convertBase(unsigned int number) {
    if (number == 0U) {
        std::printf("Number must be a positive integer (> 0).\n\n");
        return;
    }

    int highestBit = static_cast<int>(sizeof(unsigned int) * 8U) - 1;
    while (highestBit > 0 && (((number >> highestBit) & 1U) == 0U)) {
        highestBit--;
    }

    std::printf("\nNumber: %u\n", number);
    std::printf("Base 2: ");
    for (int bit = highestBit, count = 0; bit >= 0; --bit, ++count) {
        unsigned int bitVal = (number >> bit) & 1U;
        std::printf("%u", bitVal);
        (void)count;
    }

    std::printf("\n");
    std::printf("Base 8: %o\n", number);
    std::printf("Base 16: %X\n\n", number);
}

// Runs bitwise operations (&, |, ^, ~, <<, >>), counts 1 bits, and applies bitPos op.
// Parameters: firstVal - first unsigned int, secondVal - second unsigned int,
//             bitPos - bit index (0..31), op - 1:Set, 2:Clear, 3:Toggle, 4:Check.
// Returns: nothing.
void performBitOperation(unsigned int firstVal, unsigned int secondVal, int bitPos, int op) {
    int maxBit = static_cast<int>(sizeof(unsigned int) * 8U) - 1;

    if (bitPos < 0 || bitPos > maxBit) {
        std::printf("Invalid bit position! Please enter a value between 0 and %d.\n\n", maxBit);
        return;
    }

    unsigned int andRes = firstVal & secondVal;
    unsigned int orRes = firstVal | secondVal;
    unsigned int xorRes = firstVal ^ secondVal;
    unsigned int notFirst = ~firstVal;
    unsigned int notSecond = ~secondVal;
    unsigned int shlFirst = firstVal << 1U;
    unsigned int shrFirst = firstVal >> 1U;

    std::printf("\n--- Bitwise Operators (a = %u, b = %u) ---\n", firstVal, secondVal);
    std::printf("a & b  = %u | bin: ", andRes);
    printBinary32(andRes);
    std::printf("\n");

    std::printf("a | b  = %u | bin: ", orRes);
    printBinary32(orRes);
    std::printf("\n");

    std::printf("a ^ b  = %u | bin: ", xorRes);
    printBinary32(xorRes);
    std::printf("\n");

    std::printf("~a     = %u | bin: ", notFirst);
    printBinary32(notFirst);
    std::printf("\n");

    std::printf("~b     = %u | bin: ", notSecond);
    printBinary32(notSecond);
    std::printf("\n");

    std::printf("a << 1 = %u | bin: ", shlFirst);
    printBinary32(shlFirst);
    std::printf("\n");

    std::printf("a >> 1 = %u | bin: ", shrFirst);
    printBinary32(shrFirst);
    std::printf("\n");

    std::printf("Set bits (1s) in a (%u): %d\n", firstVal, countSetBits(firstVal));
    std::printf("Set bits (1s) in b (%u): %d\n", secondVal, countSetBits(secondVal));

    unsigned int mask = 1U << bitPos;
    std::printf("\n--- Bit Position Operation (pos = %d) ---\n", bitPos);

    switch (op) {
        case 1: {
            unsigned int result = firstVal | mask;
            std::printf("Set bit %d on %u -> %u (0x%X)\n\n", bitPos, firstVal, result, result);
            break;
        }
        case 2: {
            unsigned int result = firstVal & ~mask;
            std::printf("Clear bit %d on %u -> %u (0x%X)\n\n", bitPos, firstVal, result, result);
            break;
        }
        case 3: {
            unsigned int result = firstVal ^ mask;
            std::printf("Toggle bit %d on %u -> %u (0x%X)\n\n", bitPos, firstVal, result, result);
            break;
        }
        case 4: {
            unsigned int bitState = (firstVal >> bitPos) & 1U;
            std::printf("Bit %d of %u is %u\n\n", bitPos, firstVal, bitState);
            break;
        }
        default:
            std::printf("Invalid bit operation! Choose 1 (Set), 2 (Clear), 3 (Toggle), or 4 (Check).\n\n");
            break;
    }
}

// Demonstrates overflow and underflow wrap-around on integer types.
// Parameters: none.
// Returns: nothing.
void runOverflowExperiment() {
    std::printf("\n--- Overflow Experiment ---\n");

    unsigned char uCharMax = UCHAR_MAX;
    unsigned char uCharWrapped = static_cast<unsigned char>(uCharMax + 1U);
    unsigned char uCharZero = 0U;
    unsigned char uCharUnderflow = static_cast<unsigned char>(uCharZero - 1U);

    std::printf("[unsigned char] Max = %u -> Max + 1 = %u (wraps to 0)\n",
                uCharMax, uCharWrapped);
    std::printf("[unsigned char] Min = %u -> Min - 1 = %u (wraps to %u)\n",
                uCharZero, uCharUnderflow, UCHAR_MAX);

    signed char sCharMax = SCHAR_MAX;
    signed char sCharWrapped = static_cast<signed char>(static_cast<unsigned char>(sCharMax) + 1U);
    std::printf("[signed char]   Max = %d -> +1 bit pattern becomes %d (Min = %d)\n",
                sCharMax, sCharWrapped, SCHAR_MIN);

    unsigned int uIntMax = UINT_MAX;
    unsigned int uIntWrapped = uIntMax + 1U;
    std::printf("[unsigned int]  UINT_MAX = %u -> UINT_MAX + 1 = %u\n",
                uIntMax, uIntWrapped);

    unsigned int intMaxBits = static_cast<unsigned int>(INT_MAX);
    int intWrapped = static_cast<int>(intMaxBits + 1U);
    std::printf("[int]           INT_MAX  = %d -> +1 bit pattern becomes %d (INT_MIN = %d)\n\n",
                INT_MAX, intWrapped, INT_MIN);
}

// Prints the six required division/remainder expressions with a one-line note each.
// Parameters: none.
// Returns: nothing.
void testIntegerDivisionAndConversion() {
    std::printf("\n--- Integer Division and Type Conversion ---\n");

    int r1 = 7 / 2;
    std::printf("7 / 2        = %d  -- Two ints give integer division and drop the fraction.\n", r1);

    double r2 = 7.0 / 2;
    std::printf("7.0 / 2      = %.2f  -- 7.0 is double, so 2 converts to double and keeps decimal.\n", r2);

    double r3 = static_cast<double>(7) / 2;
    std::printf("(double)7/2  = %.2f  -- Casting 7 to double makes the division keep the decimal part.\n", r3);

    int r4 = 7 % 2;
    std::printf("7 %% 2        = %d  -- Remainder after dividing 7 by 2 is 1.\n", r4);

    int r5 = -7 / 2;
    std::printf("-7 / 2       = %d  -- Negative integer division rounds toward zero in C++.\n", r5);

    int r6 = -7 % 2;
    std::printf("-7 %% 2       = %d  -- Remainder has the same sign as the dividend (-7).\n\n", r6);
}
