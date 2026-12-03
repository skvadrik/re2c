// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops
// Names that only resemble the locals of vectorized loops are allowed.
/*!re2c
    re2c:YYCURSOR = "yymx->yys";
    re2c:YYLIMIT = yynn;
    re2c:YYMARKER = yysimd2;
    re2c:yych = yyb;
    re2c:YYCTXMARKER = "in->yym + in.yyn + in-> yys0";
    [a-z]+ { return 1; }
    *      { return 0; }
*/
