#include <strings.h>
#include "aliascheck.h"

struct D { void *x, *p; };
int g1, g2;
struct D src = {.p = &g1}, dst = {.p = &g2};

/* Keep the direct bcopy call instead of lowering it to llvm.memmove. */
__attribute__((no_builtin("bcopy")))
int main(void) {
	bcopy(&src, &dst, sizeof dst);
	MAYALIAS(dst.p, &g1); /* Source-to-destination propagation */
	NOALIAS(src.p, &g2); /* Destination-to-source propagation */
	return 0;
}
