// re2c $INPUT -o $OUTPUT -i --vectorize-loops --arch x86
#include <immintrin.h>
#include <stddef.h>

/*!re2c
    re2c:YYCTYPE = "unsigned char";
    re2c:YYCURSOR = yycursor;
    re2c:YYLIMIT = yylimit;
    re2c:YYFILL = "return -2;";
    re2c:YYFILL:naked = 1;
*/

static int lex_default_v32(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!re2c
        [a-z]+ { return 1; }
        *      { return 0; }
    */
}

static int lex_local_off(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!local:re2c
        re2c:vectorize:loops = 0;
        [a-z]+ { return 1; }
        *      { return 0; }
    */
}

static int lex_local_arch_none_off(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!local:re2c
        re2c:arch = none;
        re2c:vectorize:loops = 0;
        [a-z]+ { return 1; }
        *      { return 0; }
    */
}

static int lex_after_off_v32(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!re2c
        [a-z]+ { return 1; }
        *      { return 0; }
    */
}

static int lex_local_v16(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!local:re2c
        re2c:vectorize:size = 16;
        [a-z]+ { return 1; }
        *      { return 0; }
    */
}

/*!rules:re2c:shared
    [a-z]+ { return 1; }
    *      { return 0; }
*/

static int lex_use_vec(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!use:re2c:shared */
}

static int lex_use_scalar(const unsigned char *yycursor, const unsigned char *yylimit) {
    /*!use:re2c:shared
        re2c:vectorize:loops = 0;
    */
}
