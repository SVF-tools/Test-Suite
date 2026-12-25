#include "aliascheck.h"

static int g1;

static void target(int *p) {
    MAYALIAS(p, &g1);
}

static void dispatch(int mode) {
    if (mode == 0) {
        ((void (*)(long))target)(42L);
    } else {
        target(&g1);
    }
}

int main(void) {
    dispatch(1);
    return 0;
}
