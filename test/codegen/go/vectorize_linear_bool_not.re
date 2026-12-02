//go:generate re2go $INPUT -o $OUTPUT -i --vectorize-linear --syntax vectorize_linear_bool_not_go.inc
// The bounds guard of the wide reads is the negation of code:yylessthan: it must be rendered through
// the code:bool_not template of the syntax file (here redefined as `(false == (...))`).
package main

/*!max:re2c*/

// The input is padded with YYMAXFILL zeroes, so YYFILL is never needed.
func lex(s string) int {
	yyinput := append([]byte(s), make([]byte, YYMAXFILL)...)
	yycursor, yymarker := 0, 0
	_ = yymarker
	/*!re2c
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYLIMIT = "len(yyinput)";
	re2c:api:style = free-form;
	re2c:yyfill:enable = 1;
	re2c:YYFILL = "if @@ > 0 { return -2 }";

	"\x00"       { return 0 }
	"abcdefgh"   { return 8 }
	"wxyz"       { return 4 }
	"pq"         { return 2 }
	*            { return -1 }
	*/
}

func main() {
	for _, c := range []struct {
		in   string
		want int
	}{
		{"", 0}, {"abcdefgh", 8}, {"wxyz", 4}, {"pq", 2},
		{"abcdefgx", -1}, {"wxyx", -1}, {"px", -1}, {"abc", -1}, {"w", -1},
	} {
		if got := lex(c.in); got != c.want {
			panic(c.in)
		}
	}
}
