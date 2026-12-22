package main

import "fmt"

func main() {
	words := []string{"tk", "rust", "tk", "python", "tk", "go"}
	count := 0
	for _, word := range words {
		if word == "tk" {
			count++
		}
	}
	fmt.Println(count)
	fmt.Println(len(words))
}
