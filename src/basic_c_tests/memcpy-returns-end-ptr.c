#include "aliascheck.h"
#include <string.h>

extern void *mempcpy(void *, const void *, size_t);
extern void *memccpy(void *, const void *, int, size_t);
extern void *__mempcpy_chk(void *, const void *, size_t, size_t);
extern void *__memccpy_chk(void *, const void *, int, size_t, size_t);

struct BasePair { char pad, first, next; };
struct Pair { int *first, *second; };
int x, y;

int main(void) {
    {
        struct BasePair dst;
        char src = 'x';
        void *ret = memcpy(&dst.first, &src, 1);
        MAYALIAS(ret, &dst.first);
        NOALIAS(ret, &dst.next);
    }
    {
        struct BasePair a, b;
        char src = 'x';
        void *end = mempcpy(&a.first, &src, 1);
        NOALIAS(end, &src);
        void *stop = memccpy(&b.first, &src, 'x', 1);
        NOALIAS(stop, &src);
    }
    {
        struct BasePair dst;
        char src = 'x';
        volatile size_t count = 1;
        void *end = mempcpy(&dst.first, &src, count);
        NOALIAS(end, &src);
    }
    {
        struct BasePair dst;
        char src = 'x';
        void *end = mempcpy(&dst.first, &src, 0);
        MAYALIAS(end, &dst.first);
    }
    {
        struct BasePair a, b;
        char src = 'x';
        void *end = __mempcpy_chk(&a.first, &src, 1, sizeof a.first);
        NOALIAS(end, &src);
        void *stop = __memccpy_chk(&b.first, &src, 'x', 1, sizeof b.first);
        NOALIAS(stop, &src);
    }
    {
        struct Pair src, dst;
        src.first = &x;
        src.second = &y;
        mempcpy(&dst, &src, sizeof dst);
        MAYALIAS(dst.second, &y);
    }
    {
        struct Pair src, dst;
        src.first = &x;
        src.second = &y;
        __mempcpy_chk(&dst, &src, sizeof dst, sizeof dst);
        MAYALIAS(dst.second, &y);
    }
    {
        struct Pair src, dst;
        src.first = &x;
        src.second = &y;
        int c = 0;
        while (memchr(&src, c, sizeof src))
            ++c;
        memccpy(&dst, &src, c, sizeof src);
        MAYALIAS(dst.second, &y);
    }
    return 0;
}
