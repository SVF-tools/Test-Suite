/*
 * A pointer stored through a constant byte offset from a stack object goes
 * to the field at that offset: (char *)&s + offsetof(struct S, q) is &s.q.
 * The store must reach s.q, and only s.q.
 */
#include "aliascheck.h"
#include <stddef.h>

struct S
{
    int *p;
    int *q;
};

int main(void)
{
    int x, y;
    struct S s;
    s.p = &y;
    *(int **)((char *)&s + offsetof(struct S, q)) = &x;
    MAYALIAS(s.q, &x);
    NOALIAS(s.p, &x);
    return 0;
}
