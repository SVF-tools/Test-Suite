/*
 * (char *)&s + 4 points into the middle of s.p, so the field a further
 * offset reaches is not known from the fields alone. SVF makes the object
 * field-insensitive; the store must still reach s.q.
 */
#include "aliascheck.h"

struct S
{
    int *p;
    int *q;
};

int main(void)
{
    int x;
    struct S s;
    *(int **)((char *)&s + 4 + 4) = &x;
    MAYALIAS(s.q, &x);
    return 0;
}
