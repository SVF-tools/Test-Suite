/*
 * A pointer walks an array by a constant byte offset in a loop, so the
 * offset is applied any number of times. The pointer reaches field q of
 * every element; the stores must be found.
 */
#include "aliascheck.h"
#include <stddef.h>

struct S
{
    int *p;
    int *q;
};

int main(void)
{
    int x;
    struct S arr[4];
    char *c = (char *)arr;
    for (int i = 0; i < 4; i++)
    {
        *(int **)(c + offsetof(struct S, q)) = &x;
        c += sizeof(struct S);
    }
    MAYALIAS(arr[2].q, &x);
    return 0;
}
