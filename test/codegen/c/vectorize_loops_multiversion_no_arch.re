// re2c $INPUT -o $OUTPUT -i --vectorize-loops --arch x86
/*!re2c
    re2c:arch = none;
    [a-z]+ { return 1; }
    *      { return 0; }
*/
