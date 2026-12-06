/*
 * Precision of constant byte offsets, which SVF adds to each stack or
 * global object a pointer points to. 8 bytes is field b of struct A, field
 * c of struct B, and the second element of the array d, which is its first
 * field again; the objects keep their fields. A walk over an array by whole
 * elements, in a loop, stays in one field of the array.
 *
 * 8 bytes is inside field buf of struct C, which is made field-insensitive,
 * so what is stored there must be found wherever it is loaded back. c has
 * its own accessors: once every field of c and field b of a meet in one
 * pointer, an analysis that matches field labels along value flow rather
 * than tracking objects (CFL alias analysis with the PEG grammar) also lets
 * a and c alias.
 */
#include "aliascheck.h"
#include <stddef.h>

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

struct C
{
    char buf[12];
    int *e;
};

struct D
{
    int *p;
};

void set8(char *p, int *v)
{
    *(int **)(p + 8) = v;
}

void put8(char *p, int *v)
{
    *(int **)(p + 8) = v;
}

int *get8(char *p)
{
    return *(int **)(p + 8);
}

int main(void)
{
    int x, y, z;
    struct A a;
    struct B b;
    struct C c;
    struct D d[2];
    a.a = &y;
    b.d = &y;
    set8((char *)&a, &x);
    set8((char *)&b, &x);
    set8((char *)d, &x);
    MAYALIAS(a.b, &x);
    MAYALIAS(b.c, &x);
    MAYALIAS(d[1].p, &x);
    NOALIAS(a.a, &x);
    NOALIAS(b.d, &x);

    put8((char *)&c, &z);
    MAYALIAS(get8((char *)&c), &z);
    MAYALIAS(*(int **)(c.buf + 8), &z);

    struct A arr[4];
    char *w = (char *)arr;
    for (int i = 0; i < 4; i++)
    {
        *(int **)(w + offsetof(struct A, b)) = &y;
        w += sizeof(struct A);
    }
    MAYALIAS(arr[3].b, &y);
    NOALIAS(arr[3].a, &y);
    return 0;
}
