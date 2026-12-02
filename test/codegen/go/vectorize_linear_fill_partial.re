//go:generate re2go $INPUT -o $OUTPUT -i

// Parity of --vectorize-linear with the ordinary DFA with a YYFILL that supplies the input in
// chunks of 1 to 3 bytes, whatever the number of bytes requested: fewer than the 2, 4 or 8 bytes
// compared at once by the vectorized lexer. The window always ends with a zero sentinel that no
// rule reads past, so the ordinary DFA stays within yylimit; the multi-byte reads are kept within
// yylimit only by the guard on yylimit - yycursor, and that guard is decisive whenever a chain is
// cut by the end of the window. The slice ends at yylimit, so a read past it panics with an index
// out of range. Each word, prefix, near miss and pair of words is lexed after 0 to 12
// separators, so that the window ends at every position of it.
package main

import (
	"fmt"
	"os"
)

type Input struct {
	src                         string
	pos, chunk, token           int
	buf, yyinput                []byte
	yycursor, yymarker, yylimit int
}

var shortFills = 0

// Append at most chunk bytes, move the pending bytes to the start of the buffer and end the
// slice with the sentinel.
func fill(in *Input, need int) {
	n := len(in.src) - in.pos
	if n > in.chunk {
		n = in.chunk
	}
	if n < need {
		shortFills++
	}
	if n == 0 {
		return
	}
	used := copy(in.buf, in.yyinput[in.token:in.yylimit-1])
	in.yycursor -= in.token
	in.yymarker -= in.token
	in.token = 0
	copy(in.buf[used:], in.src[in.pos:in.pos+n])
	in.pos += n
	in.yylimit = used + n + 1
	in.buf[in.yylimit-1] = 0
	in.yyinput = in.buf[:in.yylimit]
}

/*!rules:re2c:partial
re2c:api = record;
re2c:YYCTYPE = byte;
re2c:YYFILL = "fill(yyrecord, @@)";

"ab"             { return 1 }
"abcd"           { return 2 }
"abcdefgh"       { return 3 }
"abcdefghijk"    { return 4 }
"abcx"           { return 5 }
"bcdefghi"       { return 6 }
"xyzzyxyzzy"     { return 7 }
"q" [0-9]+ "end" { return 8 }
[\x00] {
	if yyrecord.pos == len(yyrecord.src) && yyrecord.token == yyrecord.yylimit-1 { return 100 }
	return -1
}
* { return 0 }
*/

func lex0(yyrecord *Input) int {
	/*!use:re2c:partial
	re2c:vectorize:linear = 0;
	*/
}

func lex1(yyrecord *Input) int {
	/*!use:re2c:partial
	re2c:vectorize:linear = 1;
	*/
}

var words = []string{
	"ab", "abcd", "abcdefgh", "abcdefghijk", "abcx", "bcdefghi", "xyzzyxyzzy",
	"q123end", "q12345!", "abcdefghij", "xyzzyxyzz",
}

type token struct{ rule, length int }

func run(lex func(*Input) int, src string, chunk int) []token {
	in := &Input{src: src, chunk: chunk, buf: make([]byte, len(src)+1)}
	in.yyinput = in.buf[:1]
	in.yylimit = 1
	var out []token
	for len(out) <= len(src)+1 {
		in.token = in.yycursor
		in.yymarker = in.yycursor
		rule := lex(in)
		length := in.yycursor - in.token
		if rule == 100 {
			length = 0
		}
		out = append(out, token{rule, length})
		if rule == 100 || rule == -1 {
			break
		}
	}
	return out
}

var failures = 0

func check(src string) {
	for chunk := 1; chunk <= 3; chunk++ {
		a, b := run(lex0, src, chunk), run(lex1, src, chunk)
		total := 0
		for _, t := range a[:len(a)-1] {
			total += t.length
		}
		if last := a[len(a)-1]; last.rule != 100 || total != len(src) {
			fmt.Fprintf(os.Stderr, "chunk %d, input %q: scalar lexer ended with rule %d at %d\n",
				chunk, src, last.rule, total)
			failures++
			continue
		}
		if fmt.Sprint(a) != fmt.Sprint(b) {
			fmt.Fprintf(os.Stderr, "chunk %d, input %q: tokens differ\n%v\n%v\n", chunk, src, a, b)
			failures++
		}
	}
}

// Lex s after 0 to 12 separators.
func checkPadded(s string) {
	for pad := 0; pad <= 12; pad++ {
		check(fmt.Sprintf("%*s%s", pad, "", s))
	}
}

func main() {
	for _, w := range words {
		for i := 0; i <= len(w); i++ {
			checkPadded(w[:i])
			checkPadded(w[:i] + " ")
		}
		for i := 0; i < len(w); i++ {
			b := []byte(w)
			b[i] ^= 1
			checkPadded(string(b))
		}
		for _, v := range words {
			checkPadded(w + v)
		}
	}
	if shortFills == 0 {
		fmt.Fprintln(os.Stderr, "YYFILL never supplied fewer bytes than requested")
		failures++
	}
	if failures > 0 {
		os.Exit(1)
	}
}
