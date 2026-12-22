package main

import "fmt"

func main() {
	xs := []int{5, 2, 9, 1, 7}
	n := len(xs)
	for i := 0; i < n; i++ {
		for j := 0; j < n-1; j++ {
			if xs[j] > xs[j+1] {
				xs[j], xs[j+1] = xs[j+1], xs[j]
			}
		}
	}
	for _, x := range xs {
		fmt.Println(x)
	}
}
