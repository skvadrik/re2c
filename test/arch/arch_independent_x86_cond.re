// re2c $INPUT -o $OUTPUT -i --syntax arch_independent_x86_cond.inc
// default (none)
/*!re2c
    re2c:yyfill:enable = 0;
    "ab" { return 1; }
    * { return 0; }
*/

// second block, same output expected (the .x86 condition is always false here)
/*!re2c
    re2c:yyfill:enable = 0;
    "ab" { return 2; }
    * { return 0; }
*/
