// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops --api generic
/*!re2c
    re2c:YYSHIFT = "yym->cur += @@;";
    [a-z]+ { return 1; }
    *      { return 0; }
*/
