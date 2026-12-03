#include <stdbool.h>

extern void svf_assert(bool);

/* Signed division and arithmetic right shift of negative values. */
int main(void)
{
    int a = -2;
    int q = a / 2;
    svf_assert(q == -1);

    int b = -1;
    int r = b >> 31;
    svf_assert(r == -1);
    return 0;
}
