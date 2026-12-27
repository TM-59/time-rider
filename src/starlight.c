#include "starlight.h"

#include <math.h>

/* Not implemented yet: every climb and beam is refused, so every check against theory fails. */
double starlight_redshift(const StarlightClimb *climb) { return NAN * climb->mass; }
double starlight_clocks(const StarlightClimb *climb) { return NAN * climb->mass; }
double starlight_weak(const StarlightClimb *climb) { return NAN * climb->mass; }

int starlight_ray(const StarlightBeam *beam, StarlightPoint *points, int most, double *bend)
{
    *bend = NAN * beam->aim;
    points[0] = (StarlightPoint){NAN, NAN};
    return most > 0 ? -2 : -1;
}
