package main

import "fmt"

func main() {
	xs := []int{12, 7, 29, 4, 18, 25, 9}
	total := 0
	maximum := xs[0]
	for _, x := range xs {
		total += x
		if x > maximum {
			maximum = x
		}
	}
	fmt.Println(total)
	fmt.Println(total / len(xs))
	fmt.Println(maximum)
}
