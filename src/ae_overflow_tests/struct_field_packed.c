/* A packed struct has no padding: sizeof(struct S) is 9 and buf is at byte
 * 5. buf[3] is the last byte of s and buf[4] is one past it. */
extern void SAFE_BUFACCESS(void *buffer, int size);
extern void UNSAFE_BUFACCESS(void *buffer, int size);
struct __attribute__((packed)) S { char c; int x; char buf[4]; };
int main(void)
{
    struct S s;
    char *buf = s.buf;
    SAFE_BUFACCESS(buf, 3);
    UNSAFE_BUFACCESS(buf, 4);
    return 0;
}
