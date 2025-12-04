#include "../../Common.h"

static size_t maxJoltage(const std::string_view& bank, const size_t numberSize = 12 )
{
    if ( numberSize == 0 ) return 0;
    if ( numberSize == 1 ) return *std::max_element(bank.begin(), bank.end()) - '0';

    auto maxIt = std::max_element(bank.begin(), bank.end() - numberSize + 1);
    auto maxItDistance = std::distance(bank.begin(), maxIt);
    auto nextView = std::string_view( bank.data() + maxItDistance + 1, bank.size() - maxItDistance -1 );
    auto currDigit = (*maxIt - '0') * std::pow(10, numberSize - 1);
    auto rest = maxJoltage( nextView, numberSize - 1 );
    auto res = currDigit + rest;
    return res;
}

int main()
{
    std::ifstream in("input.txt");
    if (!in) return FILE_OPEN_FAILED;

    std::string line;
    size_t sum = 0;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        sum += maxJoltage(line);
    }

    std::cout << sum << std::endl;
    
    in.close();
    return 0;
}