// re2c $INPUT -o $OUTPUT -i --syntax arch_per_block.inc
// default (none)
/*!re2c
    re2c:yyfill:enable = 0;
    "ab" { return 1; }
    * { return 0; }
*/

// x86
/*!re2c
    re2c:yyfill:enable = 0;
    re2c:arch = x86;
    "ab" { return 2; }
    * { return 0; }
*/

// back to none
/*!re2c
    re2c:yyfill:enable = 0;
    re2c:arch = none;
    "ab" { return 3; }
    * { return 0; }
*/

/*!rules:re2c:r
    "ab" { return 4; }
    * { return 0; }
*/

// use without arch
/*!use:re2c:r
    re2c:yyfill:enable = 0;
*/

// use with x86
/*!use:re2c:r
    re2c:yyfill:enable = 0;
    re2c:arch = x86;
*/

// use again without arch
/*!use:re2c:r
    re2c:yyfill:enable = 0;
*/
