/*
 * As in field-byte-offset-interior.c, 8 bytes from field s of struct W is
 * field s.q, which set8 sets to t. The pointer that get_q loads from there
 * is t, so 8 bytes from it is field b of struct T; field a keeps its
 * contents.
 */
#include "aliascheck.h"

struct S
{
    int *p;
    char *q;
};

struct W
{
    int *z;
    struct S s;
};

struct T
{
    int *a;
    int *b;
};

void set8(char *p, char *v)
{
    *(char **)(p + 8) = v;
}

char *get_q(struct S *s)
{
    return s->q;
}

void put8(char *p, int *v)
{
    *(int **)(p + 8) = v;
}

void f(struct W *w, struct T *t, int *x, int *y)
{
    t->a = y;
    set8((char *)&w->s, (char *)t);
    put8(get_q(&w->s), x);
    MAYALIAS(t->b, x);
    NOALIAS(t->a, x);
}

int main(void)
{
    int x, y;
    struct W w;
    struct T t;
    f(&w, &t, &x, &y);
    return 0;
}
