#include "aliascheck.h"
#include <string.h>
#include <wchar.h>

extern void *__memcpy_chk(void *, const void *, size_t, size_t);
extern void *__memmove_chk(void *, const void *, size_t, size_t);
extern void *__memccpy_chk(void *, const void *, int, size_t, size_t);

struct Src { int *first, *second, *tail; };
struct Dst { int *first, *second, *tail; };
struct Pair { int *first, *second; };
int x, y;

int main(void) {
    {
        struct Src src;
        struct Dst a, b, c;
        src.first = NULL;
        src.second = &x;
        src.tail = &y;
        a.tail = b.tail = c.tail = NULL;

        __memcpy_chk(&a, &src, 2 * sizeof(int *), sizeof a);
        MAYALIAS(a.second, &x);

        __memmove_chk(&b, &src, 2 * sizeof(int *), sizeof b);
        MAYALIAS(b.second, &x);

        int stop = 0;
        while (memchr(&src, stop, 2 * sizeof(int *)))
            ++stop;
        __memccpy_chk(&c, &src, stop, 2 * sizeof(int *), sizeof c);
        MAYALIAS(c.second, &x);
    }
    {
        struct Src src;
        struct Dst a, b;
        src.first = NULL;
        src.second = &x;
        src.tail = &y;
        a.tail = b.tail = NULL;

        wchar_t *ret = wmemcpy((wchar_t *)&a, (const wchar_t *)&src, 2 * sizeof(int *) / sizeof(wchar_t));
        MAYALIAS(ret, &a);
        MAYALIAS(a.second, &x);

        wmemmove((wchar_t *)&b, (const wchar_t *)&src, 2 * sizeof(int *) / sizeof(wchar_t));
        MAYALIAS(b.second, &x);
    }
    {
        struct Pair src, dst;
        src.second = &x;
        volatile size_t count = sizeof(struct Pair) / sizeof(wchar_t);
        wmemcpy((wchar_t *)&dst, (const wchar_t *)&src, count);
        MAYALIAS(dst.second, &x);
    }
    {
        struct Pair src, dst;
        src.second = &x;
        dst.second = &y;
        wmemmove((wchar_t *)&dst, (const wchar_t *)&src, 0);
        NOALIAS(dst.second, &x);
    }
    {
        struct Pair src, dst;
        dst.second = NULL;
        src.first = &x;
        src.second = &y;
        __memcpy_chk(&dst, &src, sizeof src.first, sizeof dst);
        MAYALIAS(dst.first, &x);
    }
    return 0;
}
