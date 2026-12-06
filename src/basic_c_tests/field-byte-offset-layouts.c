/*
 * The same constant byte offset reaches a different field in each object
 * its pointer points to: 8 bytes is field b of struct A but field c of
 * struct B. SVF adds the offset to each stack or global object the pointer
 * points to, so both stores must be found.
 */
#include "aliascheck.h"

struct A
{
    int *a;
    int *b;
};

struct B
{
    int i;
    int j;
    int *c;
    int *d;
};

void set8(char *p, int *v)
{
    *(int **)(p + 8) = v;
}

int main(void)
{
    int x, y;
    struct A a;
    struct B b;
    set8((char *)&a, &x);
    set8((char *)&b, &y);
    MAYALIAS(a.b, &x);
    MAYALIAS(b.c, &y);
    return 0;
}
