#include <stdbool.h>

extern void svf_assert(bool);

/* Zero extension keeps UINT_MAX positive, sign extension keeps -1 negative,
 * and an unsigned char promotes to int as 255. */
int main(void)
{
    unsigned u = 4294967295u;
    unsigned long long a = u;
    svf_assert(a == 4294967295ULL);

    int m = -1;
    unsigned long long b = (unsigned)m;
    svf_assert(b == 4294967295ULL);

    long long c = m;
    svf_assert(c == -1LL);

    unsigned char ch = 255;
    int d = ch;
    svf_assert(d == 255);
    return 0;
}
