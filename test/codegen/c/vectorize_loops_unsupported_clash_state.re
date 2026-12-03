// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops --loop-switch --eager-skip -f
/*!re2c
    re2c:yystate = yyb0;
    [a-z]+ { return 1; }
    *      { return 0; }
*/
