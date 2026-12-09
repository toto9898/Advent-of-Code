package main

import (
	aoc "aoc/utilities"
	"fmt"
	"math"
)

func main() {
	data, err := aoc.ReadInputInts()
	if err != nil {
		return
	}

	var buckets [1000]int
	var top3 [3][2]int                                                         // {count, value}
	var bot3 = [3][2]int{{math.MaxInt, 1}, {math.MaxInt, 1}, {math.MaxInt, 1}} // {count, value}

	for _, v := range data {
		buckets[v]++
	}

	for i, cnt := range buckets {
		if cnt == 0 {
			continue
		}

		if cnt >= top3[2][0] {
			top3[0] = top3[1]
			top3[1] = top3[2]
			top3[2] = [2]int{cnt, i}
		} else if cnt >= top3[1][0] {
			top3[0] = top3[1]
			top3[1] = [2]int{cnt, i}
		} else if cnt > top3[0][0] {
			top3[0] = [2]int{cnt, i}
		}

		// part 2
		if cnt <= bot3[0][0] {
			bot3[2] = bot3[1]
			bot3[1] = bot3[0]
			bot3[0] = [2]int{cnt, i}
		} else if cnt <= bot3[1][0] {
			bot3[2] = bot3[1]
			bot3[1] = [2]int{cnt, i}
		} else if cnt < bot3[2][0] {
			bot3[0] = [2]int{cnt, i}
		}
	}

	fmt.Println(top3[0][1] * top3[1][1] * top3[2][1])
	fmt.Println(bot3[0][1] * bot3[1][1] * bot3[2][1])
}
