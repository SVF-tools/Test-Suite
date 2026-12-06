/*
 * A constant byte offset into an array of structs goes to the field at that
 * offset within its element: here field q of arr[1]. Array elements share
 * their fields, so arr[1].q is arr[i].q for every i.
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
    *(int **)((char *)arr + sizeof(struct S) + offsetof(struct S, q)) = &x;
    MAYALIAS(arr[1].q, &x);
    NOALIAS(arr[1].p, &x);
    return 0;
}
