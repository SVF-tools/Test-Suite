/*
 * Test memcpy copies by byte offset when src and dst are of different types,
 * not by flattened field index.
 */
#include <string.h>
#include "aliascheck.h"

struct S { int a, pad; void *p; };
struct D { void *x, *p; };
int g1, g2;
struct S s1 = {.p = &g1}, s2 = {.p = &g2};
struct D d1, d2;

int main() {
	int c = 0;
	memcpy(&d1, &s1, sizeof d1);
	MAYALIAS(d1.p, &g1);
	while (memchr(&s2, ++c, sizeof s2));
	memccpy(&d2, &s2, c, sizeof d2);
	MAYALIAS(d2.p, &g2);
	return 0;
}
