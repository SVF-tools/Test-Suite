/*
 * A constant byte offset from a pointer to a heap object, whose layout SVF
 * does not know: the object is made field-insensitive, and the store must
 * reach the field.
 */
#include "aliascheck.h"
#include <stddef.h>
#include <stdlib.h>

struct S
{
    int *p;
    int *q;
};

void set_q(char *s, int *v)
{
    *(int **)(s + offsetof(struct S, q)) = v;
}

int main(void)
{
    int x;
    struct S *s = malloc(sizeof(struct S));
    set_q((char *)s, &x);
    MAYALIAS(s->q, &x);
    return 0;
}
