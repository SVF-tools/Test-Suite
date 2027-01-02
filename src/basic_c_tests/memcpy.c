#include <stddef.h>
#include <string.h>
#include "aliascheck.h"

struct S { int a, pad; void *p; };
struct D { void *x, *p; };
int g;
struct S src = {.p = &g};
struct D dst, stop_dst, partial_dst;

int main(void) {
	memcpy(&dst, &src, sizeof dst);
	MAYALIAS(dst.p, &g); /* Field matching by byte offset */
	NOALIAS(dst.x, &g); /* Aliasing across destination fields */

	int c = 0;
	/* Choose a stop byte absent from the source. */
	while (memchr(&src, ++c, sizeof src))
		;
	memccpy(&stop_dst, &src, c, sizeof stop_dst);
	MAYALIAS(stop_dst.p, &g); /* Full copy with no matching stop byte */
	NOALIAS(stop_dst.x, &g); /* Aliasing across destination fields */

	memcpy(&partial_dst, &src, offsetof(struct D, p));
	NOALIAS(partial_dst.p, &g); /* Byte limit at a field boundary */
	return 0;
}
