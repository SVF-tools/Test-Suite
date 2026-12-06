/*
 * A pointer loaded through a constant byte offset from a stack object comes
 * from the field at that offset: (char *)&s + offsetof(struct S, q) is &s.q.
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
    s.q = &x;
    int *r = *(int **)((char *)&s + offsetof(struct S, q));
    MAYALIAS(r, &x);
    NOALIAS(r, &y);
    return 0;
}
