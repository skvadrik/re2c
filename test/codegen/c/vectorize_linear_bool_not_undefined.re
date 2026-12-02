// re2c $INPUT -o $OUTPUT -i --vectorize-linear --syntax vectorize_linear_bool_not_undefined.inc
// With code:bool_not undefined, --vectorize-linear is disabled with the warning
// `linear vectorization is disabled: code:bool_not is undefined [-Wvectorize-linear-disabled]`
// and no wide read is emitted. There is deliberately no main(): check_vectorize_linear.py only runs
// and inspects sources that define one; a dedicated case in that script checks this source.
#define YYCTYPE unsigned char

static int lex(const unsigned char *YYCURSOR, const unsigned char *YYLIMIT)
{
    const unsigned char *YYMARKER;
    (void)YYMARKER;
    (void)YYLIMIT;
    /*!re2c
    re2c:api:style = free-form;
    re2c:yyfill:enable = 1;
    re2c:YYFILL = "if (@@ > 0) return -2;";

    "\x00"       { return 0; }
    "abcdefgh"   { return 8; }
    "wxyz"       { return 4; }
    "pq"         { return 2; }
    *            { return -1; }
    */
}
