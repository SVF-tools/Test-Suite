/*
 * A constant byte offset from a pointer into the middle of an object:
 * p in set8 points to field s of struct W, which only an access through
 * a parameter names, and 8 bytes on from there is field s.q.
 */
#include "aliascheck.h"

struct S
{
    int *p;
    int *q;
};

struct W
{
    int *z;
    struct S s;
};

void set8(char *p, int *v)
{
    *(int **)(p + 8) = v;
}

int *get_q(struct S *s)
{
    return s->q;
}

void f(struct W *w, int *v)
{
    set8((char *)&w->s, v);
    MAYALIAS(get_q(&w->s), v);
}

int main(void)
{
    int x;
    struct W w;
    f(&w, &x);
    return 0;
}
