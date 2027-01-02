/* read and write have the same type, so only the field tells them apart.
 * The index 1 is known, so p[1].read is read1 and &ops[1].write is write1. */
#include "stdbool.h"
extern void svf_assert(bool);
struct op { int (*read)(void); int (*write)(void); };
static int read0(void) { return 1; }
static int read1(void) { return 2; }
static int write0(void) { return 3; }
static int write1(void) { return 4; }
static struct op ops[2] = { { read0, write0 }, { read1, write1 } };
static int (**current)(void) = &ops[1].write;
static void call(struct op *p)
{
    int r = p[1].read();
    svf_assert(r == 2);
}
int main(void)
{
    call(ops);
    int w = (*current)();
    svf_assert(w == 4);
    return 0;
}
