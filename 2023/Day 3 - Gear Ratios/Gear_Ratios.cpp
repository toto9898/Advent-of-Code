#include "../../Common.h"

const size_t ROW_SIZE = 141;
enum ECheckSide {
	UP,
	SIDE,
	DOWN
};

enum ERowPosition {
	FIRST,
	MID,
	LAST
};

using TCoord = std::pair<int,int>;

char			gRowUp[ROW_SIZE];
char			gRowMid[ROW_SIZE];
char			gRowDown[ROW_SIZE];
short			gCurrRow	= 0;
const TCoord	NOT_STAR	= {-1, -1};
TCoord			lastSymbol	= NOT_STAR;

std::map<TCoord, std::vector<int>> gStarMap;

bool IsSymbol(const char* row, size_t index)
{
	if (row[index] == '*') {
		lastSymbol = {gCurrRow, index};
		if (gStarMap.count(lastSymbol) == 0) {
			gStarMap.insert({lastSymbol, {}});
		}
	}
	return row[index] != '.' && !std::isdigit(row[index]);
}

bool IsAdjecentToSymbol(size_t startIndex, ECheckSide check)
{
	bool	adj		= false;
	size_t	numLen	= 0;
	
	while (gRowMid[startIndex + numLen] && std::isdigit(gRowMid[startIndex + numLen]))
		++numLen;
	
	bool	numIsAtTheStart	= startIndex == 0;
	bool	numIsAtTheEnd	= !gRowMid[startIndex + numLen];

	switch (check)
	{
	case UP:
	{
		--gCurrRow;
		if (!numIsAtTheStart)
			adj |= IsSymbol(gRowUp, startIndex-1);
		if (!numIsAtTheEnd)
			adj |= IsSymbol(gRowUp, startIndex + numLen);
		
		for (size_t i = startIndex; !adj && i < startIndex + numLen; i++) {
			adj |= IsSymbol(gRowUp, i);
		}
		++gCurrRow;
		break;
	}
	case SIDE:
	{
		if (!numIsAtTheStart)
			adj |= IsSymbol(gRowMid, startIndex-1);
		if (!numIsAtTheEnd)
			adj |= IsSymbol(gRowMid, startIndex + numLen);
		break;
	}
	case DOWN:
	{
		++gCurrRow;
		if (!numIsAtTheStart)
			adj |= IsSymbol(gRowDown, startIndex-1);
		if (!numIsAtTheEnd)
			adj |= IsSymbol(gRowDown, startIndex + numLen);
		
		for (size_t i = startIndex; !adj && i < startIndex + numLen; i++) {
			adj |= IsSymbol(gRowDown, i);
		}
		--gCurrRow;
		break;
	}
	default:
		break;
	}
	
	return adj;
}

int GetNumber(const char* row, size_t& i)
{
	int		result	= 0;
	while (row[i] && isdigit(row[i]))
	{
		result *= 10;
		result += row[i++] - '0';
	}
	return result;
}

size_t AddPartNumbersFromRow(ERowPosition rowPos)
{
	size_t sum = 0;
	for (size_t i = 0; gRowMid[i] != '\0'; i++)
	{
		if (std::isdigit(gRowMid[i])) {
			bool isPartNumber = IsAdjecentToSymbol(i, SIDE);
			switch (rowPos) {
			case FIRST:
				isPartNumber |= IsAdjecentToSymbol(i, DOWN);
				break;
			case LAST:
				isPartNumber |= IsAdjecentToSymbol(i, UP);
				break;
			case MID:
				isPartNumber |= IsAdjecentToSymbol(i, DOWN);
				isPartNumber |= IsAdjecentToSymbol(i, UP);
				break;
			}

			if (isPartNumber) {
				size_t curr = GetNumber(gRowMid, i);
				sum += curr;
				--i;

				if (lastSymbol != NOT_STAR) {
					gStarMap[lastSymbol].push_back(curr);
					lastSymbol = NOT_STAR;
				}
			}
		}
	}

	++gCurrRow;
	return sum;
}

int main() 
{
	std::ifstream in("input.txt", std::ios::in);
	if (!in) return -1337;

	size_t sum = 0;

	in.getline(gRowMid, ROW_SIZE, '\n');
	in.getline(gRowDown, ROW_SIZE, '\n');

	sum += AddPartNumbersFromRow(FIRST);

	std::swap(gRowMid, gRowUp);
	std::swap(gRowDown, gRowMid);
	while (in.getline(gRowDown, ROW_SIZE)) {
		sum += AddPartNumbersFromRow(MID);

		std::swap(gRowMid, gRowUp);
		std::swap(gRowDown, gRowMid);
	}
	
	// part 1
	sum += AddPartNumbersFromRow(LAST);

	// part 2
	sum = 0;
	for (const auto& i : gStarMap) {
		if (i.second.size() != 2) continue;

		size_t product = 1;
		for (const auto& j : i.second) {
			product *= j;
		}
		sum += product;
	}
	
	std::cout << sum << std::endl;
	
	return 0;
}
