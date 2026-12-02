// re2c $INPUT -o $OUTPUT -i --syntax vectorize_loops_unsupported_no_backward.inc
/*!re2c
    [a-z]+ { return 1; }
    *      { return 0; }
*/
