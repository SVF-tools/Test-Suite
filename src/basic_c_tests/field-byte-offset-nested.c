/*
 * Field accesses before and after a constant byte offset: 8 bytes from
 * field in of struct O is field in.c, and so is field c of the struct Inner
 * that starts 8 bytes from the start of struct O.
 */
#include "aliascheck.h"

struct Inner
{
    int *b;
    int *c;
};

struct O
{
    int *a;
    struct Inner in;
};

void set_after(struct O *o, int *v)
{
    *(int **)((char *)&o->in + 8) = v;
}

int *get_before(char *p)
{
    return ((struct Inner *)(p + 8))->c;
}

int main(void)
{
    int x, y, z;
    struct O o;
    o.a = &y;
    o.in.b = &z;
    set_after(&o, &x);
    MAYALIAS(o.in.c, &x);
    MAYALIAS(get_before((char *)&o), &x);
    NOALIAS(get_before((char *)&o), &z);
    NOALIAS(o.in.b, &x);
    NOALIAS(o.a, &x);
    return 0;
}
