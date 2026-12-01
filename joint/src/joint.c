/* joint */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* joint: hinge limits and motor torque */
static double clamp_angle(double a, double lo, double hi) {
    if (hi < lo) return -1e9;
    if (a < lo) return lo;
    if (a > hi) return hi;
    return a;
}
/* torque needed to reach a target against a load */
static double torque(double inertia, double accel, double load) {
    if (inertia <= 0.0) return -1.0;
    return inertia * accel + load;
}
int main(void) {
    check("in", clamp_angle(0.5, 0.0, 1.0) == 0.5);
    check("lo", clamp_angle(-1.0, 0.0, 1.0) == 0.0);
    check("hi", clamp_angle(9.0, 0.0, 1.0) == 1.0);
    check("bad", clamp_angle(0.5, 1.0, 0.0) < -1e8);
    check("torque", torque(2.0, 3.0, 1.0) == 7.0);
    check("t_bad", torque(0.0, 1.0, 1.0) < 0.0);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
