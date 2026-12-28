/* sizeof(struct S) is 12: three bytes of padding follow c, so buf is at
 * byte 8. buf[3] is the last byte of s and buf[4] is one past it. Without
 * the padding, buf is taken to be at byte 5 and buf[4] looks safe. */
extern void SAFE_BUFACCESS(void *buffer, int size);
extern void UNSAFE_BUFACCESS(void *buffer, int size);
struct S { char c; int x; char buf[4]; };
int main(void)
{
    struct S s;
    char *buf = s.buf;
    SAFE_BUFACCESS(buf, 3);
    UNSAFE_BUFACCESS(buf, 4);
    return 0;
}
