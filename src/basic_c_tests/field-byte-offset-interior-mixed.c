/*
 * As in field-byte-offset-interior.c, 8 bytes from field s of struct W is
 * field s.q. Here set8 is also called with a pointer to the start of a
 * struct S, so p in set8 points both to the start of t and into the middle
 * of w. Each object is read back through its own accessor.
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

int *get_tq(struct S *s)
{
    return s->q;
}

void f(struct W *w, struct S *t, int *v)
{
    set8((char *)&w->s, v);
    set8((char *)t, v);
    MAYALIAS(get_q(&w->s), v);
    MAYALIAS(get_tq(t), v);
}

int main(void)
{
    int x;
    struct W w;
    struct S t;
    f(&w, &t, &x);
    return 0;
}
