#include <stdlib.h>

int main()
{
    // no memory leaks should be reported for below lines
    void *p1 = malloc(32);
    void *p2 = realloc(realloc(NULL, 64), 256);
    void *p3 = calloc(1, 512);
    free(p1);
    p2 = realloc(p2, 0);
    free(p3);

    // memory leaks should be reported for below lines
    p1 = malloc(32);
    p2 = realloc(malloc(16), 256);
    p3 = calloc(1, 512);
    return 0;
}
