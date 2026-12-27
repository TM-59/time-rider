#include "starlight.h"

#include "schwarzschild.h"

#include <math.h>

static const double pi = 3.14159265358979323846;

static int outside(double mass, double r) { return isfinite(r) && r > 2.0 * mass; }

static int valid(const StarlightClimb *climb)
{
    return isfinite(climb->mass) && climb->mass >= 0.0 && outside(climb->mass, climb->from) &&
           outside(climb->mass, climb->to) && climb->floors > 0;
}

double starlight_redshift(const StarlightClimb *climb)
{
    if (!valid(climb)) {
        return NAN;
    }
    /* Floors that grow in proportion to the radius. */
    double growth = pow(climb->to / climb->from, 1.0 / climb->floors), r = climb->from;
    double lost = 0.0;
    for (int k = 0; k < climb->floors; k++) {
        double next = r * growth, middle = 0.5 * (r + next);
        double root = sqrt(1.0 - 2.0 * climb->mass / middle);
        double weight = climb->mass / (middle * middle * root), height = (next - r) / root;
        lost += weight * height;
        r = next;
    }
    return expm1(lost);
}

double starlight_clocks(const StarlightClimb *climb)
{
    if (!valid(climb)) {
        return NAN;
    }
    return geo_static_rate(climb->mass, climb->to) / geo_static_rate(climb->mass, climb->from) -
           1.0;
}

double starlight_weak(const StarlightClimb *climb)
{
    return valid(climb) ? climb->mass / climb->from - climb->mass / climb->to : NAN;
}

int starlight_ray(const StarlightBeam *beam, StarlightPoint *points, int most, double *bend)
{
    if (!isfinite(beam->mass) || !(beam->mass >= 0.0) || !isfinite(beam->far) ||
        !(beam->aim > 0.0) || !(beam->far > beam->aim) || !outside(beam->mass, beam->far) ||
        !(beam->spacing > 0.0)) {
        return -1;
    }
    Orbit ray;
    geo_init(&ray, GEO_LIGHT, beam->mass, beam->aim, beam->far, 0.0);
    ray.E = 1.0;
    ray.pr =
        -sqrt(1.0 - 2.0 * geo_potential((GeoField){GEO_LIGHT, beam->mass, beam->aim}, beam->far));
    double start = pi - asin(beam->aim / beam->far);
    StarlightPoint last = {INFINITY, INFINITY};
    int used = 0;
    *bend = NAN;
    for (int k = 0; k < 1000000 && ray.state == GEO_MOVING; k++) {
        StarlightPoint here = {ray.r * cos(start - ray.phi), ray.r * sin(start - ray.phi)};
        if (used < most && !(hypot(here.x - last.x, here.y - last.y) < beam->spacing)) {
            points[used++] = here;
            last = here;
        }
        Orbit before = ray;
        double step = 0.01 * ray.r;
        geo_step(&ray, step);
        if (ray.pr > 0.0 && ray.r >= beam->far) {
            /* Out again: halve the last step until it ends at the radius. */
            double low = 0.0, high = step;
            for (int half = 0; half < 60; half++) {
                double middle = 0.5 * (low + high);
                ray = before;
                geo_step(&ray, middle);
                if (ray.r < beam->far) {
                    low = middle;
                } else {
                    high = middle;
                }
            }
            /* A straight line sweeps the angle pi - 2 asin(aim / far) between the same radii. */
            *bend = ray.phi - (pi - 2.0 * asin(beam->aim / beam->far));
            break;
        }
    }
    return used;
}
