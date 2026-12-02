// re2c $INPUT -o $OUTPUT -i --vectorize-linear --syntax vectorize_linear_bool_not.inc
// The bounds guard of the wide reads is the negation of code:yylessthan: it must be rendered through
// the code:bool_not template of the syntax file (here redefined as `(0 == (...))`).
#include <assert.h>
#include <string.h>

#define YYCTYPE unsigned char

/*!max:re2c*/

// The input is copied into a buffer padded with YYMAXFILL zeroes, so YYFILL is never needed.
static int lex(const char *s)
{
    unsigned char buf[64];
    size_t n = strlen(s);
    assert(n + YYMAXFILL <= sizeof(buf));
    memcpy(buf, s, n);
    memset(buf + n, 0, YYMAXFILL);
    const unsigned char *YYCURSOR = buf, *YYLIMIT = buf + n + YYMAXFILL, *YYMARKER;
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

int main(void)
{
    assert(lex("") == 0);
    assert(lex("abcdefgh") == 8);
    assert(lex("wxyz") == 4);
    assert(lex("pq") == 2);
    assert(lex("abcdefgx") == -1);
    assert(lex("wxyx") == -1);
    assert(lex("px") == -1);
    assert(lex("abc") == -1);
    assert(lex("w") == -1);
    return 0;
}
