// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops --api record
/*!re2c
    re2c:YYCURSOR = yyn;
    [a-z]+ { return 1; }
    *      { return 0; }
*/
