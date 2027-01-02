#include <stdbool.h>

extern void svf_assert(bool);

/* ULLONG_MAX cast to long long is -1. */
int main(void)
{
    unsigned long long u = 18446744073709551615ULL;
    long long a = (long long)u;
    svf_assert(a == -1LL);
    return 0;
}
