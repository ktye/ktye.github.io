package main

import "os"

func collatz(x int) int {
	if x & 1 == 0 {
		return x >> 1
	} else {
		return 1 + 3*x
	}
}
func repeats(x int) int {
	n := 0
	for x != 1{
		n++
		x = collatz(x)
	}
	return n
}
func countdown(x int) int {
	n := 127
	j := 0
	for x > 1 {
		if repeats(x) == n {
			j = x
		}
		x--
	}
	return j
}
func main() {
	n := 9*9*9*9*9*9 //531441
	os.Exit(countdown(n)) //231
}
