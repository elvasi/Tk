package main

import "fmt"

func main() {
	scores := []int{88, 45, 92, 67, 73, 51, 99, 60}
	passed := 0
	failed := 0
	best := 0
	for _, s := range scores {
		if s >= 60 {
			passed++
		} else {
			failed++
		}
		if s > best {
			best = s
		}
	}
	fmt.Println(passed)
	fmt.Println(failed)
	fmt.Println(best)
}
