/*
 * Constant byte offsets reach fields that no access in the program names:
 * 8 bytes from the start of struct T is field b, and 8 bytes on from there,
 * or 16 bytes from the start, is field c. The other fields keep their
 * contents.
 */
#include "aliascheck.h"

struct T
{
    int *a;
    int *b;
    int *c;
};

char *next8(char *p)
{
    return p + 8;
}

void set8(char *p, int *v)
{
    *(int **)(p + 8) = v;
}

int *get16(char *p)
{
    return *(int **)(p + 16);
}

int main(void)
{
    int x, y;
    struct T t;
    t.a = &y;
    set8(next8((char *)&t), &x);
    MAYALIAS(get16((char *)&t), &x);
    NOALIAS(get16((char *)&t), &y);
    NOALIAS(t.a, &x);
    return 0;
}
