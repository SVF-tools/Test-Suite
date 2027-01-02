/* k is unknown, so table[k]() can call either function. If table[k] is read
 * as table[0], second() looks unreachable and its overflow is missed. */
extern void SAFE_BUFACCESS(void *buffer, int size);
extern void UNSAFE_BUFACCESS(void *buffer, int size);
extern int nd(void);
static void first(void) {}
static void second(void)
{
    char buf[4];
    SAFE_BUFACCESS(buf, 3);
    UNSAFE_BUFACCESS(buf, 4);
}
static void (*table[2])(void) = { first, second };
int main(void)
{
    int k = nd();
    if (k >= 0 && k < 2)
        table[k]();
    return 0;
}
