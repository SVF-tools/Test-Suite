/*
 * One constant byte offset from a pointer to several objects: 8 bytes is
 * field b of struct A, field c of struct B, and the second element of the
 * array d. A walk over an array by whole elements, in a loop, reaches the
 * same field of every element.
 *
 * 8 bytes is inside field buf of struct C, so what is stored there must be
 * found wherever it is loaded back.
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
    return 0;
}
