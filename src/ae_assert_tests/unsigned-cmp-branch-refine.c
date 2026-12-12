#include <stdbool.h>

extern void svf_assert(bool);

/* The usual bounds check (unsigned)i < n is false for a negative i, so the
 * else branch is taken and must keep the negative value of i. */
int main(void)
{
    int i = -3;
    int rejected = 0;
    if ((unsigned)i < 4u)
        rejected = 0;
    else
        rejected = 1;
    svf_assert(rejected == 1);

    int j = -3;
    int k = 0;
    if ((unsigned)j >= 4u)
        k = j;
    svf_assert(k == -3);
    return 0;
}
