// re2c $INPUT -o $OUTPUT -i --arch x86 --syntax arch_per_block.inc
// default (x86 from the command line)
/*!re2c
    re2c:yyfill:enable = 0;
    "ab" { return 1; }
    * { return 0; }
*/

// back to none
/*!re2c
    re2c:yyfill:enable = 0;
    re2c:arch = none;
    "ab" { return 2; }
    * { return 0; }
*/

// x86 again
/*!re2c
    re2c:yyfill:enable = 0;
    re2c:arch = x86;
    "ab" { return 3; }
    * { return 0; }
*/

// next block inherits the previous setting
/*!re2c
    re2c:yyfill:enable = 0;
    "ab" { return 4; }
    * { return 0; }
*/
