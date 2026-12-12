#include <stdbool.h>

extern void svf_assert(bool);

/* Logical not of a comparison is 'xor i1 %cmp, true' in LLVM IR. The i1
 * constant true is 1, so !(x < 5) is 1 for x == 7, not -1 or 255. */
int main(void)
{
    int x = 7;
    svf_assert(!(x < 5));

    int b = !(x < 5);
    svf_assert(b == 1);

    int c = !(x > 5);
    svf_assert(c == 0);

    int a[2] = {0, 0};
    a[!(x < 5)] = 3;
    svf_assert(a[1] == 3);
    return 0;
}
