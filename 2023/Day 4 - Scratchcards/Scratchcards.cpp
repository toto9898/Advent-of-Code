#include "../../Common.h"

enum EConstsnts {
	ROW_SIZE					= 116,
	WINNING_NUMBERS_START_INDEX	= 10,
	WINNING_NUMBERS_SIZE		= 10,
	MY_NUMBERS_START_INDEX		= 42,
	MY_NUMBERS_SIZE				= 25,
	CARDS_SIZE					= 204,
};

using TWinningNumbers	= std::array<short, WINNING_NUMBERS_SIZE>;
using TMyNumbers		= std::array<short, MY_NUMBERS_SIZE>;
using TCardsPoints		= std::array<size_t, CARDS_SIZE>;

template <size_t ARRAY_SIZE>
void ReadNumbers(const char* inputRow, std::array<short, ARRAY_SIZE>& numbers, const short startIndex)
{
	size_t i = 0;
	for (auto& number : numbers) {
		char firstDigit		= inputRow[startIndex + i*3];
		char secondDigit	= inputRow[startIndex + i*3 + 1];
		number	= secondDigit - '0';
		if (firstDigit != ' ')
			number += (firstDigit - '0') * 10;
		++i;
	}
}

size_t CalculateCardPoints(
	const size_t			rowIndex,
	const TWinningNumbers&	winningNumbers,
	const TMyNumbers&		myNumbers,
	TCardsPoints&			cardsPoints)
{
	size_t cardPoints			= 1;
	size_t winningNumbersCount	= 0;
	for (size_t i = 0; i < MY_NUMBERS_SIZE; i++) {
		for (size_t j = 0; j < WINNING_NUMBERS_SIZE; j++) {
			if (myNumbers[i] == winningNumbers[j]) {
				cardPoints *= 2;
				++winningNumbersCount;
				break;
			}
		}
	}
	cardPoints	/= 2;

	// part 2
	for (size_t i = 0; i < winningNumbersCount; i++) {
		cardsPoints[rowIndex] += cardsPoints[rowIndex + i + 1];
	}

	return cardPoints;
}

int main()
{
	std::ifstream in("input.txt");
	if (!in) return FILE_OPEN_FAILED;

	char	input[CARDS_SIZE][ROW_SIZE + 1];
	size_t	rowCount = 0;
	while (in.getline(input[rowCount++], ROW_SIZE + 1));

	TWinningNumbers	winningNumbers{};
	TMyNumbers		myNumbers{};
	TCardsPoints	cardsPoints{};

	std::fill(cardsPoints.begin(), cardsPoints.end(), 1);
	
	size_t totalPoints = 0;
	for (int rowIndex = rowCount - 2; rowIndex >= 0; rowIndex--) {
		ReadNumbers(input[rowIndex], winningNumbers, WINNING_NUMBERS_START_INDEX);
		ReadNumbers(input[rowIndex], myNumbers, MY_NUMBERS_START_INDEX);

		totalPoints += CalculateCardPoints(rowIndex, winningNumbers, myNumbers, cardsPoints);
	}
	
	// part 1
	std::cout << totalPoints << "\n";
	
	// part 2
	size_t sum = std::accumulate(cardsPoints.begin(), cardsPoints.end(), 0);
	std::cout << sum << "\n";
}
