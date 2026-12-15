/*
 * A struct access through a pointer of another struct type: SVF numbers
 * ((struct U *)&t)->r as field 1, but its address is 8 bytes into t, which
 * is t.p (field 2). A byte offset from it cannot be mapped to a field of t
 * by counting fields, so SVF makes t field-insensitive; the load must still
 * see t.q.
 */
#include "aliascheck.h"

struct T
{
    int i;
    int j;
    int *p;
    int *q;
};

struct U
{
    long l;
    int *r;
};

int main(void)
{
    int x;
    struct T t;
    t.q = &x;
    int *v = *(int **)((char *)&((struct U *)&t)->r + sizeof(int *));
    MAYALIAS(v, &x);
    return 0;
}
