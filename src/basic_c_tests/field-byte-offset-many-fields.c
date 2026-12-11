/*
 * An object with more fields than -field-limit (512 by default) shares one
 * field object among its fields 511 and above, so SVF does not know which of
 * them a pointer to that field object points to. &g.r510 is field 550, and 400
 * bytes before it is field 500. Adding the offset to the shared field 511 would
 * give field 461. SVF makes such an object field-insensitive instead, so the
 * store must be found.
 */
#include "aliascheck.h"

#define P10(n) int *n##0, *n##1, *n##2, *n##3, *n##4, *n##5, *n##6, *n##7, *n##8, *n##9;
#define P100(n) P10(n##0) P10(n##1) P10(n##2) P10(n##3) P10(n##4) \
    P10(n##5) P10(n##6) P10(n##7) P10(n##8) P10(n##9)

/* 600 pointer fields: field i is at byte 8 * i, and rXYZ is field 40 + XYZ. */
struct Big
{
    P10(a) P10(b) P10(c) P10(d)
    P100(r0) P100(r1) P100(r2) P100(r3) P100(r4)
    P10(r50) P10(r51) P10(r52) P10(r53) P10(r54) P10(r55)
};

struct Big g;

int main(void)
{
    int x;
    *(int **)((char *)&g.r510 - 400) = &x;
    MAYALIAS(g.r460, &x);
    return 0;
}
