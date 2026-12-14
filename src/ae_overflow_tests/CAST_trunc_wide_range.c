/* A truncated range wider than the destination type covers the whole type. */
extern void UNSAFE_BUFACCESS(void *buffer, int size);
extern int nondet(void);

int main(void)
{
    char buffer[64];
    int x = nondet();
    if (x >= 0 && x <= 300)
    {
        /* (signed char)x is in [-128, 127], not in [0, 44]: x == 100 gives 100 */
        signed char c = (signed char)x;
        UNSAFE_BUFACCESS(buffer, c);
    }
    return 0;
}
