#include <stdbool.h>

extern void svf_assert(bool);

/* Casting a negative int to unsigned keeps the bit pattern: -1 becomes
 * UINT_MAX and INT_MIN becomes 2^31. Comparing two unsigned ints only
 * compares bit patterns, so the values are widened to long long first,
 * which checks the unsigned value itself. */
int main(void)
{
    int a = -1;
    unsigned u = (unsigned)a;
    svf_assert((long long)u == 4294967295LL);
    svf_assert((long long)u != -1LL);
    svf_assert((long long)u > 0LL);

    int m = -2147483647 - 1;
    unsigned v = (unsigned)m;
    svf_assert((long long)v == 2147483648LL);
    svf_assert((long long)v > 0LL);
    return 0;
}
