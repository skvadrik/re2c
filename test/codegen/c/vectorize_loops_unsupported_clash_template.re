// re2c $INPUT -o $OUTPUT -i --vectorize-loops --syntax vectorize_loops_unsupported_clash_template.inc
/*!re2c
    [a-z]+ { return 1; }
    *      { return 0; }
*/
