package main

import (
	aoc "aoc/utilities"
	"fmt"
	"strings"
)

func MinRequiredInstr(barcode string) int {
	len := len(barcode)
	res := len

	for windowSize := 1; windowSize <= len; windowSize++ {
		failed := false
		for currWin := 0; currWin < windowSize && !failed; currWin++ {
			c := barcode[currWin]
			for winI := currWin; winI < len && !failed; winI += windowSize {
				if barcode[winI] == '?' {
					continue
				}
				if barcode[winI] != '?' && c == '?' {
					c = barcode[winI]
				}
				failed = barcode[winI] != c
			}
		}
		if !failed {
			res = windowSize
			break
		}
	}
	return res
}

func main() {
	data, err := aoc.ReadInput()
	if err != nil {
		return
	}

	res1 := 0

	for _, v := range data {
		res1 += MinRequiredInstr(v)
	}

	barcode := strings.Join(data, "")
	res2 := MinRequiredInstr(barcode)

	fmt.Println(res1)
	fmt.Println(res2)
}
