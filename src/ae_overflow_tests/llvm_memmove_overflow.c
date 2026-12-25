/* SVF#1891: llvm.memmove overflow must be reported by ae -overflow.
 * ae exits 0 even when the overflow is missed, so the companion
 * CTest property requires "Buffer Overflow". */
#include <string.h>

int main(void)
{
    char dst[4];
    char src[16] = "0123456789abcde";
    memmove(dst, src, 16);
    return dst[0];
}
