/* thermal */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* thermal: conduction between neighbours */
static double flux(double ta, double tb, double k, double area) {
    if (k < 0.0 || area < 0.0) return -1.0;
    return k * area * (ta - tb);
}
/* equilibrium is when all fluxes cancel */
static int steady(const double* f, int n) {
    if (!f || n <= 0) return -1;
    double s = 0.0;
    for (int i = 0; i < n; i++) s += f[i];
    return fabs(s) < 1e-9 ? 1 : 0;
}
int main(void) {
    check("flux", flux(10.0, 5.0, 1.0, 2.0) == 10.0);
    check("equal", flux(5.0, 5.0, 1.0, 2.0) == 0.0);
    check("f_bad", flux(1.0, 0.0, -1.0, 1.0) < 0.0);
    double ok[2] = {5.0, -5.0};
    double bad[2] = {5.0, -4.0};
    check("steady", steady(ok, 2) == 1);
    check("not_steady", steady(bad, 2) == 0);
    check("s_bad", steady(NULL, 2) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
