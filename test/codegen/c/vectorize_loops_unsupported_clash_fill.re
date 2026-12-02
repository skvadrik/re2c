// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops
/*!re2c
    re2c:YYFILL = "fill(yys12, @@)";
    [a-z]+ { return 1; }
    *      { return 0; }
*/
