#include <string.h>
#include "aliascheck.h"

struct S { int a, pad; void *p; };
struct D { void *x, *p; };
int g;
int *gp;

int main(void) {
	struct S src = { 0 };
	struct D dst;
	gp = &g;
	src.p = &gp;
	memcpy(&dst, &src, sizeof dst);
	MAYALIAS(dst.p, &gp); /* Local structs with different layouts */
	return 0;
}
