/*
 * A function with more than one return instruction.
 *
 * Clang gives a function one return block when it does not optimize, except
 * for returns marked musttail, each of which keeps its own return instruction.
 * SVF's pre-pass MergeFunctionRets then has to merge them: without it the
 * function has several exit blocks.
 */
#include "aliascheck.h"

int x, y;

int *id(int *p)
{
    return p;
}

int *pick(int *p)
{
    if (p == &x)
        __attribute__((musttail)) return id(&x);
    __attribute__((musttail)) return id(&y);
}

int main(int argc, char **argv)
{
    int *p = pick(argc > 1 ? &x : &y);
    MAYALIAS(p, &x);
    MAYALIAS(p, &y);
    return 0;
}
