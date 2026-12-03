// re2rust $INPUT -o $OUTPUT

fn lex(yyinput: &[u8]) -> isize {
    let mut yycursor: usize = 0;
    let mut yymarker: usize = 0;
    /*!re2c
        re2c:api = simple;
        re2c:yyfill:enable = 0;
        re2c:define:YYCTYPE = u8;
        re2c:yyshift:conversion = 1;

        "a" / "bc" { return yycursor as isize; }
        *          { return -1; }
    */
}

fn main() {
    assert!(lex(b"abc\0") == 1);
    assert!(lex(b"abd\0") == -1);
}
