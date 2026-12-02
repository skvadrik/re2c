// re2c $INPUT -o $OUTPUT -i --vectorize-linear --arch x86
// --vectorize-linear does not depend on --arch or on the .x86 condition: with --arch x86 the output is
// identical to the one produced for the same source without --arch (and with --arch none); see
// the "arch independence" case of check_vectorize_linear.py.
#include <assert.h>
#include <string.h>

#define YYCTYPE unsigned char

// Non-generic APIs use code:yypeek2, code:yypeek4, and code:yypeek8 directly. Without YYFILL, the
// multi-character reads are guarded by YYLIMIT via code:yylessthan.
static int lex(const char *s)
{
    const char *YYCURSOR = s, *YYLIMIT = s + strlen(s), *YYMARKER;
    (void)YYLIMIT;
    (void)YYMARKER;
    /*!re2c
    re2c:yyfill:enable = 0;
    re2c:YYLIMIT = YYLIMIT;

    *                   { return -1; }
    "SELECT"            { return 1; }
    "\x89PNG\r\n\x1a\n" { return 2; }
    */
}

int main(void)
{
    assert(lex("SELECT") == 1);
    assert(lex("\x89PNG\r\n\x1a\n") == 2);
    assert(lex("UNKNOWN") == -1);
    assert(lex("DE") == -1);
    assert(lex("SE") == -1);
    assert(lex("D") == -1);
    assert(lex("") == -1);
    return 0;
}
