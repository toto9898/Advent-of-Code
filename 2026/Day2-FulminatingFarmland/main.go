package main

import (
	aoc "aoc/utilities"
	"fmt"
)

func findNext(currColor int, availableColors [6]bool) int {
	for i := range 5 {
		furthestColor := (currColor - (i + 1) + 6) % 6
		if availableColors[furthestColor] {
			return furthestColor
		}
	}
	return -1
}

func main() {
	data, err := aoc.ReadInput()
	if err != nil {
		return
	}

	path := data[0]
	pathInt := make([]int, len(path)+1)
	pathInt[0] = 0
	for i, v := range path {
		switch v {
		case 'r':
			pathInt[i+1] = 0
		case 'o':
			pathInt[i+1] = 1
		case 'y':
			pathInt[i+1] = 2
		case 'g':
			pathInt[i+1] = 3
		case 'b':
			pathInt[i+1] = 4
		case 'v':
			pathInt[i+1] = 5
		}
	}

	var res int
	for i := range pathInt[1:] {
		toAdd := (pathInt[i+1] - pathInt[i] + 6) % 6
		if toAdd == 0 {
			toAdd = 6
		}
		res += toAdd
	}
	fmt.Println(res)

	// part 2
	//colors			:= [6]int{0,1,2,3,4,5}
	var colorAvailable [6]bool
	var colorCounts [6]int

	for _, v := range pathInt {
		colorCounts[v]++
		colorAvailable[v] = true
	}

	curr := 0
	res = (colorCounts[0] - 1) * 6
	next := findNext(curr, colorAvailable)

	for next != -1 {
		res += (next - curr + 6) % 6
		res += (colorCounts[next] - 1) * 6

		colorAvailable[curr] = false
		curr = next
		next = findNext(curr, colorAvailable)
	}
	fmt.Println(res)
}
