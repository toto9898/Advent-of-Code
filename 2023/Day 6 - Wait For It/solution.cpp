#include "../../Common.h"

const size_t	NUM_RACES	= 4;
const char*		INPUT_FILE	= "input.txt";

struct SRace
{
	size_t time = 0;
	size_t dist = 0;

	size_t GetNumWaysToWin();
};
using TRaceVec = std::array<SRace, NUM_RACES>;

int GetInput(TRaceVec& races, SRace& racePart2);

int main() 
{
	TRaceVec races;
	SRace	 racePart2;
	if (int result = GetInput(races, racePart2) != SUCCESS)
		return result;

	size_t result = 1;
	for (auto &&race : races) {
		result *= race.GetNumWaysToWin();
	}
	std::cout << result << "\n";

	std::cout << racePart2.GetNumWaysToWin() << "\n";
}

int GetInput(TRaceVec& races, SRace& racePart2)
{
	std::ifstream in(INPUT_FILE);
	if (!in) return FILE_OPEN_FAILED;

	std::string	discard, number, numberPart;
	in >> discard;
	for (auto &&race : races) {
		in >> numberPart;
		race.time = std::stoull(numberPart);
		number += numberPart;
	}
	racePart2.time = std::stoull(number);

	number = "";
	in >> discard;
	for (auto &&race : races) {
		in >> numberPart;
		race.dist = std::stoull(numberPart);
		number += numberPart;
	}
	racePart2.dist = std::stoull(number);

	return SUCCESS;
}

size_t SRace::GetNumWaysToWin()
{
	double root				= sqrt(time * time - 4*dist);
	double boundsCorrection	= root == std::ceil(root) ? 0.1 : 0.0;

	size_t firstWin	= std::ceil((time - root + boundsCorrection) / 2);
	size_t lastWin	= std::floor((time + root - boundsCorrection) / 2);

	return lastWin - firstWin + 1;
}
