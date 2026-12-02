// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops
/*!re2c
    re2c:YYLIMIT = "yym->lim";
    [a-z]+ { return 1; }
    *      { return 0; }
*/
