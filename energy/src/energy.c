/* energy */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* energy: total of a falling body should not grow */
static double energy(double m, double v, double h, double g) {
    if (m <= 0.0 || g <= 0.0) return -1.0;
    return 0.5*m*v*v + m*g*h;
}
static double drift(double e0, double e1) {
    if (e0 <= 0.0) return -1.0;
    return fabs(e1 - e0) / e0;
}
static int acceptable(double d, double tol) {
    if (tol <= 0.0) return -1;
    return d <= tol ? 1 : 0;
}
int main(void) {
    check("e", energy(1.0, 0.0, 1.0, 9.8) > 0.0);
    check("heavier", energy(2.0, 0.0, 1.0, 9.8) > energy(1.0,0.0,1.0,9.8));
    check("bad", energy(0.0, 0.0, 1.0, 9.8) < 0.0);
    check("drift", fabs(drift(10.0, 11.0) - 0.1) < 1e-9);
    check("ok", acceptable(0.01, 0.05) == 1);
    check("grow", acceptable(0.5, 0.05) == 0);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
