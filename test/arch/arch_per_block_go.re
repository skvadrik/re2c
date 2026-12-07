//go:generate re2go $INPUT -o $OUTPUT -i --syntax arch_per_block_go.inc
package main

func f1(yyinput string) int {
	var yycursor int
	/*!re2c
	    re2c:yyfill:enable = 0;
	    "ab" { return 1 }
	    * { return 0 }
	*/
}

func f2(yyinput string) int {
	var yycursor int
	/*!re2c
	    re2c:yyfill:enable = 0;
	    re2c:arch = x86;
	    "ab" { return 2 }
	    * { return 0 }
	*/
}

func f3(yyinput string) int {
	var yycursor int
	/*!re2c
	    re2c:yyfill:enable = 0;
	    re2c:arch = none;
	    "ab" { return 3 }
	    * { return 0 }
	*/
}

/*!rules:re2c:r
    "ab" { return 4 }
    * { return 0 }
*/

func f4(yyinput string) int {
	var yycursor int
	/*!use:re2c:r
	    re2c:yyfill:enable = 0;
	*/
}

func f5(yyinput string) int {
	var yycursor int
	/*!use:re2c:r
	    re2c:yyfill:enable = 0;
	    re2c:arch = x86;
	*/
}

func f6(yyinput string) int {
	var yycursor int
	/*!use:re2c:r
	    re2c:yyfill:enable = 0;
	*/
}

func main() {}
