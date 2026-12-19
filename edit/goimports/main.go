package main

import "os"

func main() {
	name := os.Args[1]
	b, e := os.ReadFile(name)
	if e != nil {
		panic(e)
	}
	out := Format(name, b)
	os.Stdout.Write(out)
}
