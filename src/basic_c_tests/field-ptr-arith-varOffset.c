/*
 * A pointer moved by a variable byte offset may point to any field
 * of the struct, so it may alias a pointer to each of its fields.
 */
#include "aliascheck.h"

struct S {
	int *x;
	int *y;
};

int main(int argc, char **argv)
{
	struct S s;
	struct S *a = &s;
	int **q = (int **)((char *)a + 8 * (argc > 0));
	MAYALIAS(q, &a->x);
	MAYALIAS(q, &a->y);
	return 0;
}
