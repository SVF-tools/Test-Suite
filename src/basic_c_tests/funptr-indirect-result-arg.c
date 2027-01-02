/*
 * The pointer that one indirect call returns is passed straight to another
 * indirect call, and nothing else uses it. The callees of both calls are
 * found together, from the same struct of function pointers. Each pair of
 * calls is in its own function.
 */
#include "aliascheck.h"

int gx;

struct ops
{
    int *(*f)(int *);
    void (*g)(int *);
    void (*k)(int *);
};

int *id(int *p)
{
    return p;
}

void check(int *q)
{
    MAYALIAS(q, &gx);
}

void check2(int *q)
{
    MAYALIAS(q, &gx);
}

void first(struct ops *o)
{
    o->g(o->f(&gx));
}

void second(struct ops *o)
{
    o->k(o->f(&gx));
}

int main(void)
{
    struct ops o;
    o.f = id;
    o.g = check;
    o.k = check2;
    first(&o);
    second(&o);
    return 0;
}
