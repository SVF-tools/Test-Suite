#include <stdbool.h>

extern void svf_assert(bool);

/* Truncating to unsigned char keeps the low 8 bits. */
int main(void)
{
    int a = 300;
    unsigned char c = (unsigned char)a;
    svf_assert(c == 44);

    int b = -1;
    unsigned char d = (unsigned char)b;
    svf_assert(d == 255);
    return 0;
}
