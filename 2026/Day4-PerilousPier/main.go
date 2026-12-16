package main

import (
	aoc "aoc/utilities"
	"fmt"
	"strings"
)

func main() {
	data, err := aoc.ReadInput()
	if err != nil {
		return
	}

	res := 0

	for _, v := range data {
		barcode := strings.TrimSpace(v)
		len := len(barcode)
		resI := len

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
				resI = windowSize
				break
			}
		}
		res += resI
	}

	fmt.Println(res)
}
