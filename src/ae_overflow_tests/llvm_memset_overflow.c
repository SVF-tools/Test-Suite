/* SVF#1891: llvm.memset overflow must be reported by ae -overflow.
 * ae exits 0 even when the overflow is missed, so the companion
 * CTest property requires "Buffer Overflow". */
#include <string.h>

int main(void)
{
    char dst[4];
    memset(dst, 'A', 16);
    return dst[0];
}
