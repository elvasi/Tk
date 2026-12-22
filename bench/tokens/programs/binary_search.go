package main

import "fmt"

func main() {
	xs := []int{3, 8, 15, 22, 37, 44, 59}
	lo := 0
	hi := len(xs) - 1
	found := -1
	for lo <= hi {
		mid := (lo + hi) / 2
		if xs[mid] == 37 {
			found = mid
			lo = hi + 1
		} else if xs[mid] < 37 {
			lo = mid + 1
		} else {
			hi = mid - 1
		}
	}
	fmt.Println(found)
}
