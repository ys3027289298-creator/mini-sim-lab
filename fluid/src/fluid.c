/* fluid */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* fluid: sph density and the rest-density ratio */
static double density(double mass, double radius) {
    if (mass <= 0.0 || radius <= 0.0) return -1.0;
    return mass / (radius*radius*radius);
}
/* pressure grows once density exceeds the rest value */
static double pressure(double rho, double rho0, double k) {
    if (rho0 <= 0.0 || k < 0.0) return -1.0;
    double d = rho - rho0;
    return d > 0.0 ? k * d : 0.0;
}
int main(void) {
    check("density", fabs(density(1.0, 1.0) - 1.0) < 1e-9);
    check("smaller_r_denser", density(1.0, 0.5) > density(1.0, 1.0));
    check("d_bad", density(0.0, 1.0) < 0.0);
    check("p", pressure(2.0, 1.0, 3.0) == 3.0);
    check("no_p", pressure(0.5, 1.0, 3.0) == 0.0);
    check("p_bad", pressure(1.0, 0.0, 3.0) < 0.0);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
