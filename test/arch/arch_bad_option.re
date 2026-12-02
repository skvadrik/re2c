// re2c $INPUT -o $OUTPUT -i --arch bad
/*!re2c
    "a" { return 1; }
    * { return 0; }
*/
