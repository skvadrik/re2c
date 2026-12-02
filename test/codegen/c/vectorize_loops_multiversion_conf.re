// re2c $INPUT -o $OUTPUT -i
#include <immintrin.h>
#include <stddef.h>

/*!re2c
    re2c:YYCTYPE = "unsigned char";
    re2c:YYCURSOR = yycursor;
    re2c:YYLIMIT = yylimit;
    re2c:YYFILL = "return -2;";
    re2c:YYFILL:naked = 1;
*/

static int lex_conf_v32(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!local:re2c
        re2c:arch = x86;
        re2c:vectorize:loops = 1;
        [a-z]+ { return 1; }
        *      { return 0; }
    */
}

static int lex_conf_v16(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!local:re2c
        re2c:arch = x86;
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 16;
        [a-z]+ { return 1; }
        *      { return 0; }
    */
}

static int lex_conf_scalar(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!re2c
        [a-z]+ { return 1; }
        *      { return 0; }
    */
}

static int lex_conf_nested_ifs(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!local:re2c
        re2c:arch = x86;
        re2c:vectorize:loops = 1;
        re2c:nested-ifs = 1;
        [a-z]+ { return 1; }
        *      { return 0; }
    */
}
