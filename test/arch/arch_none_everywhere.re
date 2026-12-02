// re2rust $INPUT -o $OUTPUT -i --arch none
/*!re2c
    re2c:arch = none;
    re2c:flags:arch = none;
    re2c:yyfill:enable = 0;
    "a" { return 1; }
    * { return 0; }
*/
