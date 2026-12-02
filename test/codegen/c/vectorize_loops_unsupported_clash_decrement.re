// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops --api generic
// The name after `-->` is not a member name.
/*!re2c
    re2c:YYSHIFT = "if (rem-->yym) ++shifts; cur += @@;";
    [a-z]+ { return 1; }
    *      { return 0; }
*/
