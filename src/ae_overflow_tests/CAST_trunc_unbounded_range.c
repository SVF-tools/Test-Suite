/* A range with an infinite bound covers the whole truncated type. */
extern void UNSAFE_BUFACCESS(void *buffer, int size);
extern int nondet(void);

int main(void)
{
    char buffer[64];
    int x = nondet();
    if (x >= 0)
    {
        /* x is in [0, +inf], so (signed char)x is in [-128, 127]:
         * x == 100 gives 100 */
        signed char c = (signed char)x;
        UNSAFE_BUFACCESS(buffer, c);
    }
    return 0;
}
