/*
 * A pointer stored through one pointer and loaded through another,
 * then moved by a variable byte offset, may point to any field of
 * the struct.
 */
#include "aliascheck.h"

struct S {
	int a;
	int b;
};

__attribute__((noinline)) void put(struct S **pp, struct S *v) { *pp = v; }
__attribute__((noinline)) struct S *get(struct S **pp) { return *pp; }

int main(int argc, char **argv)
{
	struct S o;
	struct S *cell;
	long i = argc;
	put(&cell, &o);
	char *q = (char *)get(&cell) + i;
	MAYALIAS(q, &o.b);
	return 0;
}
