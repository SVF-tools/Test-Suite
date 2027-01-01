/* p points to the first struct of ops, so p[1].run is second(). If the index
 * 1 is ignored, p[1].run is read as p[0].run and only first() is called. */
extern void SAFE_BUFACCESS(void *buffer, int size);
extern void UNSAFE_BUFACCESS(void *buffer, int size);
struct op { long id; void (*run)(void); };
static void first(void) {}
static void second(void)
{
    char buf[4];
    SAFE_BUFACCESS(buf, 3);
    UNSAFE_BUFACCESS(buf, 4);
}
static struct op ops[2] = { { 1, first }, { 2, second } };
static void call(struct op *p)
{
    p[1].run();
}
int main(void)
{
    call(ops);
    return 0;
}
