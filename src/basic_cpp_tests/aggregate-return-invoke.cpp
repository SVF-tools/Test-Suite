/*
 * A struct with pointers returned by a function that is called both outside
 * and inside a try block. The call inside the try block is an invoke in LLVM IR.
 */
#include "aliascheck.h"

struct pair { int *first; int *second; };

/* swiftcall keeps a direct LLVM aggregate return at -O0. */
__attribute__((swiftcall, noinline))
static struct pair make(int *p, int *q)
{
    if (!p)
        throw 1;
    return (struct pair){p, q};
}

int main(void)
{
    int a = 1, b = 2, c = 3, d = 4;
    struct pair outside = make(&a, &b);
    MAYALIAS(outside.first, &a);
    MAYALIAS(outside.second, &b);
    NOALIAS(outside.first, outside.second);
    try {
        struct pair inside = make(&c, &d);
        MAYALIAS(inside.first, &c);
        MAYALIAS(inside.second, &d);
        NOALIAS(inside.first, inside.second);
    } catch (int) {
    }
    return 0;
}
