#include "aliascheck.h"

struct Inner { int arr; };
struct Outer { struct Inner in; int **dptr; };
int g;
int *gp;

int main(void) {
	gp = &g;
	/* Clang lowers this aggregate initialization to llvm.memcpy. */
	struct Outer g_table[2] = {
		[1] = { .in = { .arr = 0 }, .dptr = &gp }
	};
	MAYALIAS(g_table[1].dptr, &gp); /* Pointer field in the second array element */
	return 0;
}
