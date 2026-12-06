/*
 * As in field-byte-offset-interior.c, 8 bytes from field s of struct W is
 * field s.q. Here next8 also computes a pointer to field s.p, 8 bytes from
 * the start of w, which is never used. The store 8 bytes from field s does
 * not reach field s.p.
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

char *next8(char *p)
{
    return p + 8;
}

void set8(char *p, int *v)
{
    *(int **)(p + 8) = v;
}

void f(struct W *w, int *u, int *v)
{
    w->s.p = u;
    set8((char *)&w->s, v);
    MAYALIAS(w->s.q, v);
    NOALIAS(w->s.p, v);
}

int main(void)
{
    int x, y;
    struct W w;
    next8((char *)&w);
    f(&w, &y, &x);
    return 0;
}
