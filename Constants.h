#ifndef	CONSTANTS_H
#define CONSTANTS_H

enum EError {
	SUCCESS = 0,
	FILE_OPEN_FAILED = -100,
	NOT_A_DIGIT,
	INVALID_INPUT
};
const size_t MAX_WORD_LEN = 64;

#endif // !CONSTANTS_H