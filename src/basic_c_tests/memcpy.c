/*
 * Test memcpy copies by byte offset when src and dst are of different types,
 * not by flattened field index.
 */
#include <stddef.h>
#include <string.h>
#include <strings.h>
#include "aliascheck.h"

struct Inner { int arr; };
struct Outer { struct Inner in; int **dptr; };
int *gp;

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
	MAYALIAS(d1.p, &g1); /* memcpy: field matching by byte offset */
	NOALIAS(d1.x, &g1); /* memcpy: aliasing across destination fields */
	while (memchr(&s2, ++c, sizeof s2));
	memccpy(&d2, &s2, c, sizeof d2);
	MAYALIAS(d2.p, &g2); /* memccpy: full copy with no matching stop byte */
	NOALIAS(d2.x, &g2); /* memccpy: aliasing across destination fields */

	memcpy(&partial_dst, &partial_src, offsetof(struct D, p));
	NOALIAS(partial_dst.p, &g1); /* memcpy: byte limit at a field boundary */

	bcopy(&bcopy_src, &bcopy_dst, sizeof bcopy_dst);
	MAYALIAS(bcopy_dst.p, &g1); /* bcopy: source-to-destination propagation */
	NOALIAS(bcopy_src.p, &g2); /* bcopy: destination-to-source propagation */

	/* Clang lowers this aggregate initialization to llvm.memcpy. */
	gp = &g1;
	struct Outer g_table[2] = {
		[1] = { .in = { .arr = 0 }, .dptr = &gp }
	};
	MAYALIAS(g_table[1].dptr, &gp); /* Aggregate initialization via implicit memcpy */

	struct S src = { 0 };
	struct D dst;
	src.p = &gp;
	memcpy(&dst, &src, sizeof dst);
	MAYALIAS(dst.p, &gp); /* Explicit memcpy between local structs with different layouts */
	return 0;
}
