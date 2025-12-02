#include "../../Common.h"

const char*		INPUT_FILE	= "input.txt";
const bool		PART2		= true;
const size_t	HAND_SIZE	= 5;
const size_t	TYPE_SIZE	= 15;

struct SHand
{
	std::array<char, HAND_SIZE>		hand;
	std::array<size_t, TYPE_SIZE>	type;
	size_t							bid;

	bool	operator<(const SHand& rhs) const;
};
using THandVector = std::vector<SHand>;

int GetInput(THandVector& hands);

int main()
{
	THandVector hands;
	if (int result = GetInput(hands) != SUCCESS)
		return result;

	std::sort(hands.begin(), hands.end());

	size_t winnings	 = 0;
	size_t handsSize = hands.size();
	for (size_t i = 1; i <= handsSize; i++) {
		winnings += hands[i-1].bid * i;
	}
	
	std::cout << winnings << "\n";
}

int GetInput(THandVector& hands)
{
	std::ifstream in(INPUT_FILE);
	if (!in) return FILE_OPEN_FAILED;

	std::map<char, uint8_t> map = {{'T', 10}, {'J', PART2 ? 0 : 11}, {'Q', 12}, {'K', 13}, {'A', 14}};
	for (size_t i = 2; i < 10; i++)
		map['0' + i] = i;
	
	char	hand[HAND_SIZE];
	SHand	handWithBid;
	while ((in >> hand) && (in >> handWithBid.bid)) {
		std::fill(handWithBid.type.begin(), handWithBid.type.end(), 0);
		
		for (size_t i = 0; i < HAND_SIZE; i++) {
			char c = map[hand[i]];
			handWithBid.hand[i] = c;
			++handWithBid.type[c];
		}

		if (PART2) {
			auto jCount = handWithBid.type[map['J']];
			handWithBid.type[map['J']] = 0;

			std::sort(std::rbegin(handWithBid.type), std::rend(handWithBid.type));
			handWithBid.type[0] += jCount;
		}
		else {
			std::sort(std::rbegin(handWithBid.type), std::rend(handWithBid.type));
		}
		hands.push_back(handWithBid);
	}

	return SUCCESS;
}

bool SHand::operator<(const SHand &rhs) const
{
	auto less = [](const auto& arr1, const auto& arr2){
		return std::lexicographical_compare(std::begin(arr1), std::end(arr1), std::begin(arr2), std::end(arr2));
	};

	bool isLess = less(type, rhs.type);
	if (!isLess && !less(rhs.type, type)) {
		isLess = less(hand, rhs.hand);
	}

	return isLess;
}
