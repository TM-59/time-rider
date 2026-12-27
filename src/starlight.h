#ifndef STARLIGHT_H
#define STARLIGHT_H

/* Light in the field of a star (handbook S42, and S24 for the bending), G = c = 1. */

typedef struct {
    double mass;
    double from, to; /* Schwarzschild radii of the source and of the receiver, above 2 mass */
    int floors;      /* of the ladder between them */
} StarlightClimb;

/* Redshift z = received over emitted wavelength - 1, added up floor by floor: over a floor of the
 * height h light loses the share g h of its frequency, g being the weight per mass that a resting
 * person feels there. NaN for a climb that is refused. */
double starlight_redshift(const StarlightClimb *climb);

/* The same from the rates of two resting clocks: sqrt((1 - 2M/to) / (1 - 2M/from)) - 1. */
double starlight_clocks(const StarlightClimb *climb);

/* The weak-field formula M/from - M/to. */
double starlight_weak(const StarlightClimb *climb);

typedef struct {
    double mass;    /* at the origin */
    double aim;     /* distance at which the ray would pass without the star */
    double far;     /* radius at which it is followed from and to */
    double spacing; /* of the recorded points */
} StarlightBeam;

typedef struct {
    double x, y;
} StarlightPoint;

/* Follows a ray that comes along x, writes up to `most` points of it and returns their number, or
 * -1 for a beam that is refused. *bend is the angle by which the ray leaves off its line, NaN when
 * the star swallows it. */
int starlight_ray(const StarlightBeam *beam, StarlightPoint *points, int most, double *bend);

#endif
