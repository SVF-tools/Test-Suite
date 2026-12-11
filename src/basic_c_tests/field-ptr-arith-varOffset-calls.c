/*
 * A pointer passed down eight calls and then moved by a variable
 * byte offset may point to any field of the struct.
 */
#include "aliascheck.h"

struct S {
	int a;
	int b;
};

__attribute__((noinline)) char *f1(char *p, long i) { return p + i; }
__attribute__((noinline)) char *f2(char *p, long i) { return f1(p, i); }
__attribute__((noinline)) char *f3(char *p, long i) { return f2(p, i); }
__attribute__((noinline)) char *f4(char *p, long i) { return f3(p, i); }
__attribute__((noinline)) char *f5(char *p, long i) { return f4(p, i); }
__attribute__((noinline)) char *f6(char *p, long i) { return f5(p, i); }
__attribute__((noinline)) char *f7(char *p, long i) { return f6(p, i); }
__attribute__((noinline)) char *f8(char *p, long i) { return f7(p, i); }

int main(int argc, char **argv)
{
	struct S o;
	long i = argc;
	char *q = f8((char *)&o, i);
	MAYALIAS(q, &o.b);
	return 0;
}
