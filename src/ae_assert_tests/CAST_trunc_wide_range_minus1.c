#include "stdbool.h"
extern void svf_assert(bool);
extern int nondet(void);
/* A range with 2^8 - 1 values does not cover the whole truncated type,
 * so truncation keeps the precise wrapped range. */
int main() {
    int x = nondet();
    if (x >= 128 && x <= 382) {
        /* 255 values: (signed char)x is in [-128, 126], never 127 */
        signed char c = (signed char)x;
        svf_assert(c >= -128 && c <= 126);
    }
    return 0;
}
