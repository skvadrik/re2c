//go:generate re2go $INPUT -o $OUTPUT
package main

func lexUint(yyinput string) int {
	var yycursor, yymarker uint

	/*!re2c
	re2c:api = simple;
	re2c:yyfill:enable = 0;
	re2c:define:YYCTYPE = byte;
	re2c:yyshift:conversion = 1;

	"a" / "bc" { return int(yycursor) }
	*          { return -1 }
	*/
}

func lexInt(yyinput string) int {
	var yycursor, yymarker int

	/*!re2c
	re2c:api = simple;
	re2c:yyfill:enable = 0;
	re2c:define:YYCTYPE = byte;
	re2c:yyshift:conversion = 1;
	re2c:YYPTYPE = int;

	"a" / "bc" { return int(yycursor) }
	*          { return -1 }
	*/
}

func main() {
	if lexUint("abc\000") != 1 {
		panic("lexUint: expected 1")
	}
	if lexUint("abd\000") != -1 {
		panic("lexUint: expected -1")
	}
	if lexInt("abc\000") != 1 {
		panic("lexInt: expected 1")
	}
	if lexInt("abd\000") != -1 {
		panic("lexInt: expected -1")
	}
}
