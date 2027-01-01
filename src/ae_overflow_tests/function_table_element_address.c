/* Clang writes &table[1] in the initializer as table plus 8 bytes. If the
 * 8 is ignored or read as an element index, current points to first(). */
extern void SAFE_BUFACCESS(void *buffer, int size);
extern void UNSAFE_BUFACCESS(void *buffer, int size);
static void first(void) {}
static void second(void)
{
    char buf[4];
    SAFE_BUFACCESS(buf, 3);
    UNSAFE_BUFACCESS(buf, 4);
}
static void (*table[2])(void) = { first, second };
static void (**current)(void) = &table[1];
int main(void)
{
    (*current)();
    return 0;
}
