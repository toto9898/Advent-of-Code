package main

import (
	aoc "aoc/utilities"
	"fmt"
)

func main() {
	data, err := aoc.ReadInput()
	if err != nil {
		return
	}

	res := 0
	lenData := len(data)

	for squareSize := lenData; squareSize > 1; squareSize-- {
		movesXY := lenData - squareSize + 1
		for i := range movesXY {
			for j := range movesXY {
				if data[i][j] == '#' && data[i][j+squareSize-1] == '#' && data[i+squareSize-1][j] == '#' && data[i+squareSize-1][j+squareSize-1] == '#' {
					res++
				}
			}
		}
	}

	fmt.Println(res)
}
