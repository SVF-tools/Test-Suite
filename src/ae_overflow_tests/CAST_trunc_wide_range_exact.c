/* A range with exactly 2^8 or 2^16 values covers the whole truncated type. */
extern void UNSAFE_BUFACCESS(void *buffer, int size);
extern int nondet(void);

int main(void)
{
    char buffer[64];
    int x = nondet();
    if (x >= 0 && x <= 255)
    {
        /* 256 values: (signed char)x is in [-128, 127] */
        signed char c = (signed char)x;
        UNSAFE_BUFACCESS(buffer, c);
    }
    if (x >= 64 && x <= 65599)
    {
        /* 65536 values: (short)x is in [-32768, 32767], x == 100 gives 100 */
        short s = (short)x;
        UNSAFE_BUFACCESS(buffer, s);
    }
    return 0;
}
