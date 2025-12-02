#include "../../Common.h"

enum EConstants {
	SEED_SIZE	= 20,
};

struct CRange {
	size_t	srcStart, destStart, length;

	bool	operator==(const size_t seed) const;
	bool	operator<(const size_t seed) const;
	bool	operator<(const CRange& rhs) const;
	size_t	GetNextNumber(const size_t seed) const;
};
using TMap = std::vector<CRange>;

int				GetInput(size_t* seeds, std::vector<TMap>& maps);
const CRange	BinarySearchSeed(const TMap& map, size_t seed);
size_t			GetLocation(size_t seed, const std::vector<TMap>& maps);

int main() 
{
	size_t seeds[SEED_SIZE];
	std::vector<TMap> maps;

	if (int result = GetInput(seeds, maps) != SUCCESS)
		return result;

	// part 1
	size_t minLocation = (size_t)-1;
	for (size_t i = 0; i < SEED_SIZE; i++) {
		minLocation = std::min(minLocation, GetLocation(seeds[i], maps));
	}
	std::cout << minLocation << "\n";
	
	// part 2
	minLocation = (size_t)-1;
	for (size_t i = 0; i < SEED_SIZE; i += 2) {
		for (size_t j = 0; j < seeds[i + 1]; j++) {
			size_t seed = seeds[i] + j;
			minLocation = std::min(minLocation, GetLocation(seed, maps));
		}
	}
	std::cout << minLocation << "\n";
}

size_t GetLocation(size_t seed, const std::vector<TMap>& maps)
{
	for (auto&& map : maps) {
		auto range = BinarySearchSeed(map, seed);
		seed = range.GetNextNumber(seed);
	}
	return seed;
}

const CRange BinarySearchSeed(const TMap& map, size_t seed)
{
	size_t left = 0;
	size_t right = map.size();

	while (left < right) {
		size_t mid = left + (right - left) / 2;

		if (map[mid] == seed) {
			return map[mid];
		} else if (map[mid] < seed) {
			left = mid + 1;
		} else {
			right = mid;
		}
	}

	return {seed, seed, 1};
}

size_t CRange::GetNextNumber(const size_t seed) const 
{
	if (seed >= srcStart && seed < srcStart + length)
		return seed + (destStart - srcStart);
	return (size_t)-1;
}

int GetInput(size_t* seeds, std::vector<TMap>& maps)
{
	std::ifstream in("input.txt", std::ios::in);
	if (!in) return FILE_OPEN_FAILED;

	std::string row;
	in >> row;

	for (size_t rowIndex = 0; rowIndex < SEED_SIZE; rowIndex++) {
		in >> seeds[rowIndex];
	}

	while (std::getline(in, row)) {
		if (row.empty()) continue;

		maps.push_back({});
		auto& map = maps.back();

		while (std::getline(in, row)) {
			if (row.empty()) break;

			map.emplace_back(CRange());
			auto& range = map.back();

			std::stringstream ss(row);
			ss >> range.destStart;
			ss >> range.srcStart;
			ss >> range.length;
		}

		std::sort(map.begin(), map.end());
	}

	return SUCCESS;
}


bool CRange::operator==(const size_t seed) const 
{
	return seed >= this->srcStart && seed < this->srcStart + length;
}

bool CRange::operator<(const size_t seed) const 
{
	return !(*this == seed) && this->srcStart < seed;
}

bool CRange::operator<(const CRange& rhs) const 
{
	return srcStart < rhs.srcStart;
}
