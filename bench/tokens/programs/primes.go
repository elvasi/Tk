package main

import "fmt"

func prime(n int) bool {
	if n < 2 {
		return false
	}
	for d := 2; d < n; d++ {
		if n%d == 0 {
			return false
		}
	}
	return true
}

func main() {
	count := 0
	for i := 2; i < 50; i++ {
		if prime(i) {
			count++
		}
	}
	fmt.Println(count)
}
