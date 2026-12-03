#include <stdbool.h>

extern void svf_assert(bool);

/* Signed/unsigned casts between 8-bit and 16-bit values at their limits. */
int main(void)
{
    unsigned char c = 255;
    signed char s = (signed char)c;
    svf_assert(s == -1);

    signed char t = -1;
    unsigned char d = (unsigned char)t;
    svf_assert(d == 255);

    signed char u = -128;
    unsigned char e = (unsigned char)u;
    svf_assert(e == 128);

    unsigned short w = 65535;
    short x = (short)w;
    svf_assert(x == -1);
    return 0;
}
