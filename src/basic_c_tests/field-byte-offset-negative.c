/*
 * A negative byte offset from a field, as in container_of: 8 bytes before
 * &t.c is &t.b, so the store must reach t.b.
 *
 * The second case is the example of SVF issue #1657: 4 bytes before &s.c in a
 * global is &s.b, and not &s.c.
 */
#include "aliascheck.h"

struct T
{
    int *a;
    int *b;
    int *c;
};

struct S
{
    int a, b, c;
} s;

int main(void)
{
    int x;
    struct T t;
    *(int **)((char *)&t.c - sizeof(int *)) = &x;
    MAYALIAS(t.b, &x);

    int *pc = &s.c;
    int *pb = (int *)((char *)pc - 4);
    MAYALIAS(pb, &s.b);
    return 0;
}
