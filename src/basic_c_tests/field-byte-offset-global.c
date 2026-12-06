/*
 * A constant byte offset from a global is a constant expression; it goes to
 * the field at that offset as an instruction does.
 */
#include "aliascheck.h"
#include <stddef.h>

struct S
{
    int *p;
    int *q;
};

struct S g;

int main(void)
{
    int x, y;
    g.p = &y;
    *(int **)((char *)&g + offsetof(struct S, q)) = &x;
    MAYALIAS(g.q, &x);
    NOALIAS(g.p, &x);
    return 0;
}
