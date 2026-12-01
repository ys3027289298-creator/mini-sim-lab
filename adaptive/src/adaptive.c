/* adaptive */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* adaptive: pick a step from the local error estimate */
static double step_for(double error, double target, double h) {
    if (error <= 0.0 || target <= 0.0 || h <= 0.0) return -1.0;
    double f = target / error;
    double s = h * pow(f, 0.2);     /* 5th order controller */
    if (s > h * 2.0) s = h * 2.0;
    if (s < h * 0.5) s = h * 0.5;
    return s;
}
/* the step must shrink when the error exceeds the target */
static int shrink(double error, double target) {
    if (target <= 0.0) return -1;
    return error > target ? 1 : 0;
}
int main(void) {
    check("grow", step_for(0.01, 0.1, 0.1) > 0.1);
    check("shrink_step", step_for(1.0, 0.1, 0.1) < 0.1);
    check("clamped", step_for(1e-6, 0.1, 0.1) <= 0.2 + 1e-9);
    check("bad", step_for(0.0, 0.1, 0.1) < 0.0);
    check("shrink", shrink(1.0, 0.1) == 1);
    check("s_bad", shrink(1.0, 0.0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
