/* A 64-bit range with 2^32 + 1 values covers the whole 32-bit type, even
 * though its truncated bounds are equal:
 * (int)-2147483648 == (int)2147483648 == INT_MIN. */
extern void UNSAFE_BUFACCESS(void *buffer, int size);
extern long long nondet_ll(void);

int main(void)
{
    char buffer[64];
    long long y = nondet_ll();
    if (y >= -2147483648LL && y <= 2147483648LL)
    {
        /* (int)y is in [INT_MIN, INT_MAX], not [INT_MIN, INT_MIN]:
         * y == 100 gives 100 */
        int i = (int)y;
        UNSAFE_BUFACCESS(buffer, i);
    }
    return 0;
}
