// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops --tags
/*!re2c
    re2c:tags:prefix = yys;
    [a-z]+ { return 1; }
    *      { return 0; }
*/
