#include <stdbool.h>

extern void svf_assert(bool);

/* Casting an unsigned value above INT_MAX to int gives a negative value. */
int main(void)
{
    unsigned u = 4294967295u;
    int a = (int)u;
    svf_assert(a == -1);
    svf_assert(a < 0);

    unsigned v = 3000000000u;
    int b = (int)v;
    svf_assert(b < 0);
    return 0;
}
