/* SVF#1891: llvm.memmove.p0.p0.i32 overflow must be reported by ae -overflow.
 * ae exits 0 even when the overflow is missed, so the companion
 * CTest property requires "Buffer Overflow".
 * generate_bc.sh compiles this test for a 32-bit target. Use compiler
 * builtins to avoid requiring 32-bit libc headers. */

int main(void)
{
    char dst[4];
    char src[16] = "0123456789abcde";
    __builtin_memmove(dst, src, 16);
    return dst[0];
}
