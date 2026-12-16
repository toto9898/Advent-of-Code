package aoc

import (
	"os"
	"path/filepath"
	"strconv"
	"strings"
)

func ReadInput() ([]string, error) {
	cwd, _ := os.Getwd()
	path := filepath.Join(cwd, "input.txt")
	//path := filepath.Join(cwd, "input_test.txt")

	data, err := os.ReadFile(path)
	if err != nil {
		return []string{}, err
	}

	strs := strings.Split(strings.TrimSpace(string(data)), "\n")
	for i := range strs {
		strs[i] = strings.TrimSpace(strs[i])
	}
	return strs, err
}

func ReadInputInts() ([]int, error) {
	var dataInts []int
	inputList, err := ReadInput()
	if err != nil {
		return dataInts, err
	}

	for i := range inputList {
		n, err := strconv.Atoi(strings.TrimSpace(inputList[i]))
		if err != nil {
			return dataInts, err
		}

		dataInts = append(dataInts, n)
	}
	return dataInts, err
}
