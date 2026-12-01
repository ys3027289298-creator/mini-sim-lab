/* broad */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* broad: uniform grid cell count for a particle set */
static int cells(double extent, double cell) {
    if (extent <= 0.0 || cell <= 0.0) return -1;
    int n = (int)(extent / cell);
    return n < 1 ? 1 : n;
}
/* cost = cells to clear plus particles to insert */
static int cost(int grid, int particles) {
    if (grid < 1 || particles < 0) return -1;
    return grid + particles;
}
int main(void) {
    check("cells", cells(10.0, 1.0) == 10);
    check("min1", cells(0.1, 1.0) == 1);
    check("c_bad", cells(0.0, 1.0) == -1);
    check("cost", cost(10, 5) == 15);
    check("more_cells", cost(100, 5) > cost(10, 5));
    check("cost_bad", cost(0, 5) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
