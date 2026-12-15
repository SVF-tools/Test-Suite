/*
 * container_of: a negative constant byte offset from a pointer to a field
 * gives the start of the enclosing object. A load through it, directly or
 * through field p, must find what was stored in field p.
 */
#include "aliascheck.h"
#include <stddef.h>

struct S
{
    int *p;
    int *q;
};

struct S *container_of_q(int **pq)
{
    return (struct S *)((char *)pq - offsetof(struct S, q));
}

int main(void)
{
    int x;
    struct S s;
    s.p = &x;
    struct S *t = container_of_q(&s.q);
    MAYALIAS(t->p, &x);
    int **pp = (int **)container_of_q(&s.q);
    MAYALIAS(*pp, &x);
    return 0;
}
