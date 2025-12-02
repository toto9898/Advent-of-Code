#include "../../Common.h"

int main() 
{
	std::ifstream in("input.txt");

	const size_t MAX_RED	= 12;
	const size_t MAX_GREEN	= 13;
	const size_t MAX_BLUE	= 14;
	size_t		 sum		= 0;

	std::string	row;
	for (size_t i = 1; std::getline(in, row); ++i) {
		std::stringstream rowStream(row);

		// remove "Game <i>:"
		std::string token;
		rowStream >> token >> token;

		int maxRed = 0, maxGreen = 0, maxBlue = 0;
		while (rowStream >> token) {
			int count = std::stoi(token);

			rowStream >> token;
			if (!std::strncmp(token.c_str(), "red", 3)) {
				maxRed = std::max(maxRed, count);
			}
			else if (!std::strncmp(token.c_str(), "green", 5)) {
				maxGreen = std::max(maxGreen, count);
			}
			else if (!std::strncmp(token.c_str(), "blue", 4)) {
				maxBlue = std::max(maxBlue, count);
			}
			else {
				return INVALID_INPUT;
			}
		}

		// part 1
		// if (maxRed <= MAX_RED && maxGreen <= MAX_GREEN && maxBlue <= MAX_BLUE)
		//	sum += i;

		// part 2
		sum += maxRed * maxGreen * maxBlue;
	}
	
	std::cout << sum << std::endl;

	in.close();
	return 0;
}