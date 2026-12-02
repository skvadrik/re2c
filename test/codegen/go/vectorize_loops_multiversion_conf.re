//go:generate re2go $INPUT -o $OUTPUT -i
package main

import (
	"fmt"
	"math/bits"
	"simd/archsimd"
)

func lexScalarBefore(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!re2c
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;

	[a-z]+ { return yycursor }
	"\x00" { return 0 }
	*      { return -1 }
	*/
}

func lexConfVec32(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!local:re2c
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;
	re2c:arch = x86;
	re2c:vectorize:loops = 1;

	[a-z]+ { return yycursor }
	"\x00" { return 0 }
	*      { return -1 }
	*/
}

func lexConfVec16(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!local:re2c
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;
	re2c:arch = x86;
	re2c:vectorize:loops = 1;
	re2c:vectorize:size = 16;

	[a-z]+ { return yycursor }
	"\x00" { return 0 }
	*      { return -1 }
	*/
}

func lexScalarAfter(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!re2c
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;

	[a-z]+ { return yycursor }
	"\x00" { return 0 }
	*      { return -1 }
	*/
}

func makeInput(n int, breakPos int, breakByte byte) []byte {
	buf := make([]byte, n+1)
	for i := 0; i < n; i++ {
		buf[i] = byte('a' + (i % 26))
	}
	if breakPos >= 0 && breakPos < n {
		buf[breakPos] = breakByte
	}
	buf[n] = 0
	return buf
}

func main() {
	lengths := []int{0, 1, 15, 16, 17, 31, 32, 33, 64, 65, 100}
	stopBytes := []byte{'!', '0', 'A', 0xff}
	checked := 0

	check := func(buf []byte, expected int, label string) {
		ref := lexScalarBefore(buf)
		if ref != expected {
			panic(fmt.Sprintf("%s: lexScalarBefore=%d, expected=%d", label, ref, expected))
		}
		cases := []struct {
			name string
			fn   func([]byte) int
		}{
			{"lexScalarAfter", lexScalarAfter},
			{"lexConfVec32", lexConfVec32},
			{"lexConfVec16", lexConfVec16},
		}
		for _, tc := range cases {
			got := tc.fn(buf)
			if got != ref {
				panic(fmt.Sprintf("%s: %s=%d, ref=%d", label, tc.name, got, ref))
			}
		}
		checked++
	}

	for _, n := range lengths {
		buf := makeInput(n, -1, 0)
		check(buf, n, fmt.Sprintf("pure(len=%d)", n))

		positions := []int{0, 1, 15, 16, 17, 31, 32, 33, 63, 64, 65, n / 2, n - 1}
		seen := make(map[int]bool)
		for _, pos := range positions {
			if pos < 0 || pos >= n || seen[pos] {
				continue
			}
			seen[pos] = true
			exp := pos
			if pos == 0 {
				exp = -1
			}
			for _, sb := range stopBytes {
				buf := makeInput(n, pos, sb)
				check(buf, exp, fmt.Sprintf("break(len=%d,pos=%d,byte=0x%02x)", n, pos, sb))
			}
		}
	}

	fmt.Printf("OK: %d cases\n", checked)
}
