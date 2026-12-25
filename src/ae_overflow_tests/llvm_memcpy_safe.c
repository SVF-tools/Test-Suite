/* SVF#1891: an in-bounds llvm.memcpy must not be reported as an overflow.
 * The companion CTest property rejects a "Buffer Overflow" report. */
#include <string.h>

int main(void)
{
    char dst[16];
    char src[16] = "0123456789abcde";
    memcpy(dst, src, 16);
    return dst[0];
}
