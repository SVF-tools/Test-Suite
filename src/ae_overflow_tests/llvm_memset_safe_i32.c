/* SVF#1891: an in-bounds llvm.memset.p0.i32 must not be reported as an overflow.
 * The companion CTest property rejects a "Buffer Overflow" report.
 * generate_bc.sh compiles this test for a 32-bit target. Use compiler
 * builtins to avoid requiring 32-bit libc headers. */

int main(void)
{
    char dst[16];
    __builtin_memset(dst, 'A', 16);
    return dst[0];
}
