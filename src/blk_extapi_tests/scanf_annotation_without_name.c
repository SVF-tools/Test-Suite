/*
 * read_record is annotated with SCANF:FormatArg1 (see extapi/scanf_like_extapi.c).
 * Its "%d" output must not make u.p point to the black hole under -blk,
 * although the function name does not contain "scanf".
 *
 * The output shares its storage with the pointer u.p, so the check does not
 * depend on how SVF maps the output to a field.
 */
#include "aliascheck.h"

int read_record(const char *src, const char *format, ...);

union U
{
    int n;
    int *p;
};

int main(void)
{
    int x, y;
    union U u;
    u.p = &x;
    read_record("1", "%d", &u.n);
    int *q = u.p;
    MAYALIAS(q, &x);
    NOALIAS(q, &y);
    return 0;
}
