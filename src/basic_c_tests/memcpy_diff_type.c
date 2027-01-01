/*
 * Test memcpy copies by byte offset when src and dst are of different types,
 * not by flattened field index.
 */
#include <stddef.h>
#include <string.h>
#include <strings.h>
#include "aliascheck.h"

struct S { int a, pad; void *p; };
struct D { void *x, *p; };
int g1, g2;
struct S s1 = {.p = &g1}, s2 = {.p = &g2};
struct D d1, d2;
struct S partial_src = {.p = &g1};
struct D partial_dst;
struct D bcopy_src = {.p = &g1}, bcopy_dst = {.p = &g2};

/* Keep the direct bcopy call instead of lowering it to llvm.memmove. */
__attribute__((no_builtin("bcopy")))
int main() {
	int c = 0;
	memcpy(&d1, &s1, sizeof d1);
	MAYALIAS(d1.p, &g1);
	NOALIAS(d1.x, &g1);
	while (memchr(&s2, ++c, sizeof s2));
	memccpy(&d2, &s2, c, sizeof d2);
	MAYALIAS(d2.p, &g2);
	NOALIAS(d2.x, &g2);

	/* Stop immediately before p. */
	memcpy(&partial_dst, &partial_src, offsetof(struct D, p));
	NOALIAS(partial_dst.p, &g1);

	/* bcopy takes the source first and must not copy back into it. */
	bcopy(&bcopy_src, &bcopy_dst, sizeof bcopy_dst);
	MAYALIAS(bcopy_dst.p, &g1);
	NOALIAS(bcopy_src.p, &g2);
	return 0;
}
