// re2c $INPUT -o $OUTPUT -i --recursive-functions --arch x86 --vectorize-loops
/*!re2c
    re2c:yyfn:sep = "_";
    re2c:YYFN = ["lexrec_static int", "in_Input*", "yyb0_Input*"];
    re2c:YYCURSOR = "in->cur";
    re2c:YYLIMIT = "in->lim";
    re2c:YYMARKER = "in->mar";
    re2c:YYFILL = "return -2;";
    [a-z]+ { return 1; }
    *      { return 0; }
*/
