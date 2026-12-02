// re2c $INPUT -o $OUTPUT -i
// Parity of --vectorize-linear with the ordinary DFA with a YYFILL that supplies the input in
// chunks of 1 to 3 characters, whatever the number of characters requested: fewer than the 2, 4
// or 8 characters compared at once by the vectorized lexer. The window always ends with a zero
// sentinel that no rule reads past, so the ordinary DFA stays within YYLIMIT; the multi-character
// reads are kept within YYLIMIT only by the guard on YYLIMIT - YYCURSOR, and that guard is
// decisive whenever a chain is cut by the end of the window. Each word, prefix, near miss and
// pair of words is lexed after 0 to 12 separators, so that the window ends at every position of
// it. On POSIX systems the window ends just before an inaccessible page, so that a read past
// YYLIMIT faults even without AddressSanitizer.
#if defined(__unix__) || defined(__APPLE__)
#define _DEFAULT_SOURCE
#define _DARWIN_C_SOURCE
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/mman.h>
#include <unistd.h>
#define GUARD_PAGE 1
#endif

typedef struct {
    const unsigned char* src;
    size_t srclen, srcpos, chunk;
    // The window is [tok, lim): pending characters followed by the sentinel; `lim` is fixed.
    unsigned char *lim, *cur, *tok, *mar;
} Input;

static unsigned char* window_base = NULL;
static size_t window_size = 0;
static size_t short_fills = 0;
static int failures = 0;

// Append at most `chunk` characters and keep the window at the end of the buffer.
static void fill(Input* in, size_t need) {
    size_t n = in->srclen - in->srcpos;
    if (n > in->chunk) n = in->chunk;
    if (n < need) ++short_fills;
    if (n == 0) return;
    const size_t used = (size_t)(in->lim - 1 - in->tok);
    unsigned char* const tok = in->lim - 1 - used - n;
    memmove(tok, in->tok, used);
    in->cur = tok + (in->cur - in->tok);
    in->mar = tok + (in->mar - in->tok);
    in->tok = tok;
    memcpy(in->lim - 1 - n, in->src + in->srcpos, n);
    in->srcpos += n;
    in->lim[-1] = 0;
}

// Returns the rule number, 100 at the end of input, -1 on error; `*len` is the token length.
typedef int (*lex_t)(Input*, size_t*);
struct word { const char* str; size_t len; };

/*!rules:re2c:partial
    "ab"                         { *len = (size_t)(in->cur - in->tok); return 1; }
    "abcd"                       { *len = (size_t)(in->cur - in->tok); return 2; }
    "abcdefgh"                   { *len = (size_t)(in->cur - in->tok); return 3; }
    "abcdefghijk"                { *len = (size_t)(in->cur - in->tok); return 4; }
    "abcx"                       { *len = (size_t)(in->cur - in->tok); return 5; }
    "bcdefghi"                   { *len = (size_t)(in->cur - in->tok); return 6; }
    "xyzzyxyzzy"                 { *len = (size_t)(in->cur - in->tok); return 7; }
    "q" [0-9]+ "end"             { *len = (size_t)(in->cur - in->tok); return 8; }
    [\x00]                       {
        *len = 0;
        return in->srcpos == in->srclen && in->tok == in->lim - 1 ? 100 : -1;
    }
    *                            { *len = (size_t)(in->cur - in->tok); return 0; }
*/

static int partial_0(Input* in, size_t* len) {
    in->tok = in->mar = in->cur;
    /*!use:re2c:partial
        re2c:api:style = free-form;
        re2c:YYCTYPE = "unsigned char";
        re2c:YYCURSOR = in->cur;
        re2c:YYMARKER = in->mar;
        re2c:YYLIMIT = in->lim;
        re2c:YYFILL = "fill(in, @@);";
        re2c:vectorize:linear = 0;
    */
}

static int partial_1(Input* in, size_t* len) {
    in->tok = in->mar = in->cur;
    /*!use:re2c:partial
        re2c:api:style = free-form;
        re2c:YYCTYPE = "unsigned char";
        re2c:YYCURSOR = in->cur;
        re2c:YYMARKER = in->mar;
        re2c:YYLIMIT = in->lim;
        re2c:YYFILL = "fill(in, @@);";
        re2c:vectorize:linear = 1;
    */
}

static const struct word words[] = {
    {"ab", 2},
    {"abcd", 4},
    {"abcdefgh", 8},
    {"abcdefghijk", 11},
    {"abcx", 4},
    {"bcdefghi", 8},
    {"xyzzyxyzzy", 10},
    {"q123end", 7},
    {"q12345!", 7},
    {"abcdefghij", 10},
    {"xyzzyxyzz", 9},
    {NULL, 0}
};

#define MAX_INPUT 64

static size_t run(lex_t f, const unsigned char* src, size_t len, size_t chunk,
        int* rules, size_t* lens) {
    Input in;
    in.src = src;
    in.srclen = len;
    in.srcpos = 0;
    in.chunk = chunk;
    in.lim = window_base + window_size;
    in.lim[-1] = 0;
    in.cur = in.tok = in.mar = in.lim - 1;
    size_t ntok = 0;
    for (;;) {
        size_t l = 0;
        const int r = f(&in, &l);
        rules[ntok] = r;
        lens[ntok] = l;
        ++ntok;
        if (r == 100 || r == -1 || ntok == MAX_INPUT + 2) break;
    }
    return ntok;
}

static void check(const unsigned char* src, size_t len) {
    int r1[MAX_INPUT + 2], r2[MAX_INPUT + 2];
    size_t l1[MAX_INPUT + 2], l2[MAX_INPUT + 2];
    for (size_t chunk = 1; chunk <= 3; ++chunk) {
        const size_t n1 = run(partial_0, src, len, chunk, r1, l1);
        const size_t n2 = run(partial_1, src, len, chunk, r2, l2);
        size_t total = 0;
        for (size_t i = 0; i + 1 < n1; ++i) total += l1[i];
        if (r1[n1 - 1] != 100 || total != len) {
            fprintf(stderr, "chunk %d, input '%.*s': scalar lexer ended with rule %d at %d\n",
                (int)chunk, (int)len, (const char*)src, r1[n1 - 1], (int)total);
            ++failures;
            continue;
        }
        if (n1 != n2 || memcmp(r1, r2, n1 * sizeof(int)) != 0
                || memcmp(l1, l2, n1 * sizeof(size_t)) != 0) {
            fprintf(stderr, "chunk %d, input '%.*s': tokens differ\n",
                (int)chunk, (int)len, (const char*)src);
            ++failures;
        }
    }
}

// Lex `str` with `len` characters after 0 to 12 separators.
static void check_padded(const char* str, size_t len) {
    unsigned char src[MAX_INPUT];
    for (size_t pad = 0; pad <= 12; ++pad) {
        memset(src, ' ', pad);
        memcpy(src + pad, str, len);
        check(src, pad + len);
    }
}

int main(void) {
#ifdef GUARD_PAGE
    const size_t page = (size_t)sysconf(_SC_PAGESIZE);
    window_size = page;
    unsigned char* map = (unsigned char*)mmap(NULL, 2 * page, PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (map == MAP_FAILED || mprotect(map + page, page, PROT_NONE) != 0) {
        fprintf(stderr, "cannot map the window\n");
        return 2;
    }
    window_base = map;
#else
    window_size = 4096;
    window_base = (unsigned char*)malloc(window_size);
    if (window_base == NULL) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }
#endif
    char buf[MAX_INPUT];
    for (const struct word* w = words; w->str; ++w) {
        for (size_t i = 0; i <= w->len; ++i) {
            check_padded(w->str, i);
            memcpy(buf, w->str, i);
            buf[i] = ' ';
            check_padded(buf, i + 1);
        }
        for (size_t i = 0; i < w->len; ++i) {
            memcpy(buf, w->str, w->len);
            buf[i] = (char)(buf[i] ^ 1);
            check_padded(buf, w->len);
        }
        for (const struct word* v = words; v->str; ++v) {
            memcpy(buf, w->str, w->len);
            memcpy(buf + w->len, v->str, v->len);
            check_padded(buf, w->len + v->len);
        }
    }
    if (short_fills == 0) {
        fprintf(stderr, "YYFILL never supplied fewer characters than requested\n");
        ++failures;
    }
#ifdef GUARD_PAGE
    munmap(map, 2 * page);
#else
    free(window_base);
#endif
    return failures > 0 ? 1 : 0;
}
