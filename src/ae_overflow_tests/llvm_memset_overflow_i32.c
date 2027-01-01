/* SVF#1891: llvm.memset.p0.i32 out-of-bounds access.
 * generate_bc.sh compiles this test for a 32-bit target. Use compiler
 * builtins to avoid requiring 32-bit libc headers. */
extern void UNSAFE_BUFACCESS(void *buffer, int size);

int main(void)
{
    char dst[4];
    __builtin_memset(dst, 'A', 16);
    UNSAFE_BUFACCESS(dst, 15);
    return 0;
}
