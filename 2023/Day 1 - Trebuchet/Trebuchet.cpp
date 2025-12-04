#include "../../Common.h"

struct SDigitStr
{
    constexpr SDigitStr(const char* inStr): 
        str(inStr),
        len(std::char_traits<char>::length(inStr))
    {}

    const char* str;
    const size_t len;
};

int IsDigit(const char* word, size_t len)
{
    // the strings are sorted lexicographically for faster searching
    constexpr static SDigitStr    digitsStr[]    = { "eight", "five", "four", "nine", "one", "seven", "six", "three", "two" };
    constexpr static int         digits[]    = { 8, 5, 4, 9, 1, 7, 6, 3, 2 };

    if (std::isdigit(word[0])) {
        return word[0] - '0';
    }

    for (size_t i = 0; i < 9; i++) {
        // instead if strncmp, we can use custom search algorithm and take advantage of the sorted state of digitsStr
        if (std::strncmp(digitsStr[i].str, word, digitsStr[i].len) == 0) {
            return digits[i];
        }
    }
    
    return NOT_A_DIGIT;
}

#include <iostream>
int main()
{

    std::ifstream in("input.txt");
    if (!in) return FILE_OPEN_FAILED;

    size_t sum = 0;
    char word[MAX_WORD_LEN];
    while (in.getline(word, MAX_WORD_LEN)) {
        const size_t len = strlen(word);
        short         firstDigit    = len;
        short         lastDigit    = len;

        for (size_t i = 0; word[i] != '\0'; i++) {
            firstDigit = IsDigit(word + i, len - i);
            if (firstDigit != NOT_A_DIGIT) {
                break;
            }
        }

        for (int i = len - 1; i >= 0; --i) {
            short tmpLastDigit = IsDigit(word + i, len - i);
            if (tmpLastDigit != NOT_A_DIGIT) {
                lastDigit = tmpLastDigit;
                break;
            }
        }

        if (firstDigit != NOT_A_DIGIT && lastDigit != NOT_A_DIGIT) {
            sum += firstDigit*10 + lastDigit;
        }
    }
    
    std::cout << sum << std::endl;
    
    in.close();
    return 0;
}