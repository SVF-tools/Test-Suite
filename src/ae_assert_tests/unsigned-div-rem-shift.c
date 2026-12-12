#include <stdbool.h>

extern void svf_assert(bool);

/* Unsigned division, remainder and right shift (udiv, urem, lshr) of
 * values with the top bit set. These are held as negative values in AE,
 * so the signed operations give -1 >> 28 == -1 instead of 15. */
int main(void)
{
    int x = -8;
    unsigned y = (unsigned)x >> 28;
    svf_assert(y == 15u);

    unsigned u = 4294967295u;
    unsigned d = u / 2u;
    svf_assert(d == 2147483647u);

    unsigned r = u % 10u;
    svf_assert(r == 5u);

    unsigned h = 2147483648u;
    svf_assert((h >> 31) == 1u);
    return 0;
}
