/*
 * reallocarray and xrealloc move the contents of the old block to the new
 * one, like realloc.
 */
#include "aliascheck.h"

void *reallocarray(void *ptr, size_t nmemb, size_t size);
void *xrealloc(void *ptr, size_t size);

int a, b;

int main() {
	int **arr = malloc(sizeof(int *));
	arr[0] = &a;
	arr = reallocarray(arr, 4, sizeof(int *));
	MAYALIAS(arr[0], &a);
	NOALIAS(arr[0], &b);

	int **brr = malloc(sizeof(int *));
	brr[0] = &b;
	brr = xrealloc(brr, 4 * sizeof(int *));
	MAYALIAS(brr[0], &b);
	NOALIAS(brr[0], &a);
	return 0;
}
