/* read and write have the same type, so only the field tells them apart.
 * k is unknown but the field is known: ops[k].read is read0 or read1, and
 * ops[k].write is write0 or write1. */
#include "stdbool.h"
extern void svf_assert(bool);
extern int nd(void);
struct op { void (*read)(int); void (*write)(int); };
static void read0(int x) { svf_assert(x == 1); }
static void read1(int x) { svf_assert(x == 1); }
static void write0(int x) { svf_assert(x == 2); }
static void write1(int x) { svf_assert(x == 2); }
static struct op ops[2] = { { read0, write0 }, { read1, write1 } };
int main(void)
{
    int k = nd();
    if (k >= 0 && k < 2)
    {
        ops[k].read(1);
        ops[k].write(2);
    }
    return 0;
}
