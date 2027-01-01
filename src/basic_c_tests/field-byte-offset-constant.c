/*
 * A constant byte offset into a constant object: 4 bytes from the start of
 * cs is field b. A constant object holds no pointers, so the check is on
 * the address itself.
 */
#include "aliascheck.h"

struct C
{
    int a;
    int b;
};

const struct C cs = { 1, 2 };

const int *at4(const char *p)
{
    return (const int *)(p + 4);
}

int main(void)
{
    const int *p = at4((const char *)&cs);
    MAYALIAS(p, &cs.b);
    return 0;
}
