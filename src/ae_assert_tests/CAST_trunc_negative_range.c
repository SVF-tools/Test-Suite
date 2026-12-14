#include "stdbool.h"
extern void svf_assert(bool);
extern int nondet(void);
/* Truncating negative ranges that do not cover the whole destination type
 * keeps the precise (wrapped) range. */
int main() {
    int x = nondet();
    if (x >= -100 && x <= -10) {
        /* fits in signed char: unchanged */
        signed char c = (signed char)x;
        svf_assert(c >= -100 && c <= -10);
    }
    if (x >= -384 && x <= -130) {
        /* 255 values: (signed char)x is in [-128, 126], never 127 */
        signed char d = (signed char)x;
        svf_assert(d >= -128 && d <= 126);
    }
    return 0;
}
