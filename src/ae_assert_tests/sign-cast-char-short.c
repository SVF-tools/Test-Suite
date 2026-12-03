#include <stdbool.h>

extern void svf_assert(bool);

/* Signed/unsigned casts between 8-bit and 16-bit values at their limits.
 * unsigned char/short are promoted to int before comparing, so these
 * checks see the unsigned value (e.g. 255), not the bit pattern (-1). */
int main(void)
{
    unsigned char c = 255;
    signed char s = (signed char)c;
    svf_assert(s == -1);

    signed char t = -1;
    unsigned char d = (unsigned char)t;
    svf_assert(d == 255);
    svf_assert(d != -1);

    signed char u = -128;
    unsigned char e = (unsigned char)u;
    svf_assert(e == 128);

    unsigned char f = 200;
    svf_assert(f > 100);
    int g = f + f;
    svf_assert(g == 400);

    unsigned short w = 65535;
    short x = (short)w;
    svf_assert(x == -1);

    unsigned short y = (unsigned short)-1;
    svf_assert(y == 65535);
    svf_assert(y != -1);
    return 0;
}
