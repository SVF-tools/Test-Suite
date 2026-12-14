#include "stdbool.h"
extern void svf_assert(bool);
extern long long nondet_ll(void);
/* Truncating a 64-bit range that does not cover the whole 32-bit type keeps
 * the precise (wrapped) range. */
int main() {
    long long y = nondet_ll();
    if (y >= 2147483648LL && y <= 2147483658LL) {
        /* 2^31 .. 2^31 + 10 wraps to INT_MIN .. INT_MIN + 10 */
        int i = (int)y;
        svf_assert(i >= -2147483647 - 1 && i <= -2147483638);
    }
    if (y >= -5 && y <= 5) {
        /* fits in int: unchanged */
        int j = (int)y;
        svf_assert(j >= -5 && j <= 5);
    }
    return 0;
}
