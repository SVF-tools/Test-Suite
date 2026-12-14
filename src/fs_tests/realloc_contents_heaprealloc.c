/*
 * HeapReAlloc(heap, flags, mem, size) moves the contents of its third
 * argument's block to the new one.
 */
#include "aliascheck.h"

void *HeapAlloc(void *hHeap, unsigned int dwFlags, unsigned long dwBytes);
void *HeapReAlloc(void *hHeap, unsigned int dwFlags, void *lpMem,
                  unsigned long dwBytes);

int a, b;

int main() {
	void *heap = malloc(1);
	int **arr = HeapAlloc(heap, 0, sizeof(int *));
	arr[0] = &a;
	arr = HeapReAlloc(heap, 0, arr, 4 * sizeof(int *));
	MAYALIAS(arr[0], &a);
	NOALIAS(arr[0], &b);
	return 0;
}
