/* A negative range with 2^8 + 1 values covers the whole truncated type,
 * even though its truncated bounds are equal:
 * (signed char)-512 == (signed char)-256 == 0. */
extern void UNSAFE_BUFACCESS(void *buffer, int size);
extern int nondet(void);

int main(void)
{
    char buffer[64];
    int x = nondet();
    if (x >= -512 && x <= -256)
    {
        /* (signed char)x is in [-128, 127], not [0, 0]: x == -412 gives 100 */
        signed char c = (signed char)x;
        UNSAFE_BUFACCESS(buffer, c);
    }
    return 0;
}
