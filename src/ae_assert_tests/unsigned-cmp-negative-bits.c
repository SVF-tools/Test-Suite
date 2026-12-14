#include <stdbool.h>

extern void svf_assert(bool);

/* An unsigned value with the top bit set (UINT_MAX, 2^31) compares above
 * every value below 2^31, even though its bit pattern read as int is
 * negative. */
int main(void)
{
    unsigned u = 4294967295u;
    svf_assert(u > 5u);
    svf_assert(u >= 4294967295u);
    svf_assert(u > 2147483647u);

    unsigned v = 2147483648u;
    svf_assert(v > 2147483647u);
    svf_assert(u > v);
    svf_assert(1u < v);

    int taken = 0;
    if (u > 5u)
        taken = 1;
    svf_assert(taken == 1);
    return 0;
}
