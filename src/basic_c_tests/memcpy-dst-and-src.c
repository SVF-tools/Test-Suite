#include "aliascheck.h"
#include <string.h>

int x, y;

int main(void) {
    {
        int *src = &x, *a = &y;
        memcpy(&a, &src, sizeof src);
        MAYALIAS(a, &x);
    }
    {
        char dst[4], src[] = "a";
        char *ret = strncpy(dst, src, sizeof dst);
        MAYALIAS(ret, dst);
    }
    return 0;
}
