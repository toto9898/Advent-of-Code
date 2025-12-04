#include "../../Common.h"

int main()
{
    std::ifstream in("input.txt");
    if (!in) return FILE_OPEN_FAILED;

    std::vector<std::pair<size_t, size_t>> ranges;
    std::string line;
    std::getline(in, line);
    
    for (const auto& token : std::views::split(line, ',')) {
        auto parts = std::views::split(token, '-') | std::ranges::to<std::vector>();
        ranges.emplace_back(std::stoull(std::string(parts[0].begin(), parts[0].end())), 
                           std::stoull(std::string(parts[1].begin(), parts[1].end())));
    }
    
    // Collect all valid integers from ranges
    std::set<size_t> valid_numbers;
    for (const auto& [start, end] : ranges) {
        for (size_t i = start; i <= end; ++i) {
            // Check if number is formed by two concatenated equal numbers
            size_t len = std::log10(i) + 1;
            if (len % 2 != 0) continue; // must be even length
            size_t halfNum = i / static_cast<size_t>(std::pow(10, len / 2));
            size_t modNum = i % static_cast<size_t>(std::pow(10, len / 2));
            if (halfNum == modNum) {
                valid_numbers.insert(i);
            }
        }
    }

    // Collect all valid integers from ranges
    std::set<size_t> valid_numbers2;
    for (const auto& [start, end] : ranges) {
        for (size_t i = start; i <= end; ++i) {
            std::string s = std::to_string(i);
            size_t len = s.length();
            
            // Try all possible pattern lengths (from 1 to len/2)
            bool is_repeating = false;
            for (size_t pattern_len = 1; pattern_len <= len / 2; ++pattern_len) {
                if (len % pattern_len != 0) continue; // length must divide evenly
                
                std::string pattern = s.substr(0, pattern_len);
                bool matches = true;
                for (size_t j = pattern_len; j < len; j += pattern_len) {
                    if (s.substr(j, pattern_len) != pattern) {
                        matches = false;
                        break;
                    }
                }
                
                if (matches) {
                    is_repeating = true;
                    break;
                }
            }
            
            if (is_repeating) {
                valid_numbers2.insert(i);
            }
        }
    }
    
    
    size_t total = 0;
    for (const auto& num : valid_numbers) {
        total += num;
    }

    size_t total2 = 0;
    for (const auto& num : valid_numbers2) {
        total2 += num;
    }
    
    std::cout << "Total: " << total << std::endl;
    std::cout << "Total2: " << total2 << std::endl;

    in.close();
    return 0;
}