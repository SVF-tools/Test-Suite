#include <stdbool.h>

extern void svf_assert(bool);
extern int nondet(void);

/* The usual bounds check (unsigned)i < n is false for a negative i, so the
 * else branch is taken and must keep the negative values of i. */
int main(void)
{
    int i = -3;
    int rejected = 0;
    if ((unsigned)i < 4u)
        rejected = 0;
    else
        rejected = 1;
    svf_assert(rejected == 1);

    int j = nondet();
    if (j < -3 || j > 10)
        return 0;
    if ((unsigned)j >= 4u)
    {
        /* Reached for j in [-3, -1]. */
        if (j < 0)
            svf_assert(j >= -3);
    }
    return 0;
}
