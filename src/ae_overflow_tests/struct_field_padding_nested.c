/* sizeof(struct Outer) is 16: inner is at byte 4 and buf at byte 8 of inner,
 * both after padding. So buf[3] is the last byte of o and buf[4] is one
 * past it. */
extern void SAFE_BUFACCESS(void *buffer, int size);
extern void UNSAFE_BUFACCESS(void *buffer, int size);
struct Inner { char c; int x; char buf[4]; };
struct Outer { char c; struct Inner inner; };
int main(void)
{
    struct Outer o;
    char *buf = o.inner.buf;
    SAFE_BUFACCESS(buf, 3);
    UNSAFE_BUFACCESS(buf, 4);
    return 0;
}
