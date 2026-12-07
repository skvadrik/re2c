// re2c $INPUT -o $OUTPUT -i --vectorize-loops --arch none --syntax vectorize_loops_arch_independent.inc
int lex_arch_indep(const unsigned char **pcur, const unsigned char *yylimit) {
    const unsigned char *yycursor = *pcur;
    const unsigned char *yymarker = yycursor;
    (void)yymarker;
    /*!re2c
        re2c:YYCTYPE = "unsigned char";
        re2c:YYCURSOR = yycursor;
        re2c:YYLIMIT = yylimit;
        re2c:YYMARKER = yymarker;
        re2c:YYFILL = "return -2;";
        re2c:YYFILL:naked = 1;
        [a-z]+    { *pcur = yycursor; return 1; }
        "!" / ";" { *pcur = yycursor; return 2; }
        "\x00"    { *pcur = yycursor; return 0; }
        *         { *pcur = yycursor; return 3; }
    */
}
