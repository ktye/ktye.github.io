package main

import fm "goimports/format"
import "unsafe"

//export format
func format(n int32) int32 {
	b := make([]byte, n)
	fill(uintptr(unsafe.Pointer(&b[0])))

	out := fm.Format("file.go", b)
	return int32(len(out))
}

//go:wasmimport env fill
func fill(ptr uintptr) 

func main() {}
