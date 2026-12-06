/*
 * Two constant byte offsets in a row: (char *)&t + 8 is &t.b, and 8 bytes
 * further is &t.c.
 */
#include "aliascheck.h"
#include <stddef.h>

struct T
{
    int *a;
    int *b;
    int *c;
};

int main(void)
{
    int x;
    struct T t;
    *(int **)((char *)&t + offsetof(struct T, b) + sizeof(int *)) = &x;
    MAYALIAS(t.c, &x);
    NOALIAS(t.a, &x);
    NOALIAS(t.b, &x);
    return 0;
}
