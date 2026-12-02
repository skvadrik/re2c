// re2c $INPUT -o $OUTPUT -i --vectorize-loops --syntax vectorize_loops_arch_unsupported.inc
/*!re2c
    [a-z]+ { return 1; }
    *      { return 0; }
*/
