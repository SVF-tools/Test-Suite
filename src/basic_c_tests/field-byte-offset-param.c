/*
 * A constant byte offset from a pointer that is not a stack or global
 * object: which field it reaches depends on what the pointer points to.
 * SVF adds the offset to each object the pointer points to; the store must
 * reach s.q.
 */
#include "aliascheck.h"
#include <stddef.h>

struct S
{
    int *p;
    int *q;
};

void set_q(struct S *s, int *v)
{
    *(int **)((char *)s + offsetof(struct S, q)) = v;
}

int main(void)
{
    int x;
    struct S s;
    set_q(&s, &x);
    MAYALIAS(s.q, &x);
    return 0;
}
