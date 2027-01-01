/*
 * A call through a table of function pointers that passes the object
 * holding the table as the first argument.
 */
#include "aliascheck.h"

struct obj;
typedef void (*method)(struct obj*, int*, int*);

struct obj {
	method *table;
};

void first(struct obj *o, int *p, int *q) {
}

void second(struct obj *o, int *p, int *q) {
	// if the call through the table is resolved,
	// p and q will alias due to CS1
	MAYALIAS(p,q);
}

method table[2] = { first, second };

int main() {
	int x;
	struct obj o;
	o.table = table;
	o.table[1](&o, &x, &x); // CS1
	return 0;
}
