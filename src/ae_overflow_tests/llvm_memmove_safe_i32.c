/* SVF#1891: llvm.memmove.p0.p0.i32 in-bounds access.
 * generate_bc.sh compiles this test for a 32-bit target. Use compiler
 * builtins to avoid requiring 32-bit libc headers. */
extern void SAFE_BUFACCESS(void *buffer, int size);

int main(void)
{
    char dst[16];
    char src[16] = "0123456789abcde";
    __builtin_memmove(dst, src, 16);
    SAFE_BUFACCESS(dst, 15);
    SAFE_BUFACCESS(src, 15);
    return 0;
}
