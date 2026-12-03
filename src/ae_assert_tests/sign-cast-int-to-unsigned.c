#include <stdbool.h>

extern void svf_assert(bool);

/* Casting a negative int to unsigned keeps the bit pattern:
 * -1 becomes UINT_MAX and INT_MIN becomes 2^31. */
int main(void)
{
    int a = -1;
    unsigned u = (unsigned)a;
    svf_assert(u == 4294967295u);

    int m = -2147483647 - 1;
    unsigned v = (unsigned)m;
    svf_assert(v == 2147483648u);
    return 0;
}
