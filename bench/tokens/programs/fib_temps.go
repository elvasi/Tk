package main

import "fmt"

func main() {
	a, b := 0, 1
	for i := 0; i < 10; i++ {
		fmt.Println(a)
		a, b = b, a+b
	}
	temps := []int{0, 20, 37, 100}
	for _, c := range temps {
		fmt.Println(c*9/5 + 32)
	}
}
