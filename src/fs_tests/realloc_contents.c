/*
 * realloc moves the contents of the old block to the new one.
 */
#include "aliascheck.h"

struct S { int k; int *p; int *q; };
int a, b;

int main() {
	int **arr = malloc(sizeof(int *));
	arr[0] = &a;
	arr = realloc(arr, 4 * sizeof(int *));
	MAYALIAS(arr[0], &a);

	struct S *s = malloc(sizeof(struct S));
	s->q = &b;
	s = realloc(s, 2 * sizeof(struct S));
	MAYALIAS(s->q, &b);
	NOALIAS(s->q, &a);
	return 0;
}
