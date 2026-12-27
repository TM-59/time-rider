#include "collision.h"

#include <math.h>

Collision collision_pair(double m1, double v1, double m2, double v2, double boost)
{
    Collision out = {0};
    if (!(m1 > 0.0 && m2 > 0.0) || !isfinite(m1) || !isfinite(m2) ||
        !(fabs(v1) < 1.0 && fabs(v2) < 1.0 && fabs(boost) < 1.0)) {
        return out;
    }
    const double masses[] = {m1, m2}, velocities[] = {v1, v2};
    double gamma = 1.0 / sqrt((1.0 - boost) * (1.0 + boost));
    for (int i = 0; i < 2; i++) {
        double v = velocities[i];
        double energy = masses[i] / sqrt((1.0 - v) * (1.0 + v));
        double momentum = energy * v;
        out.energy[i] = gamma * (energy - boost * momentum);
        out.momentum[i] = gamma * (momentum - boost * energy);
        out.total_energy += out.energy[i];
        out.total_momentum += out.momentum[i];
    }
    double minus = out.total_energy - out.total_momentum;
    double plus = out.total_energy + out.total_momentum;
    if (!(minus > 0.0 && plus > 0.0) || !isfinite(minus) || !isfinite(plus)) {
        return (Collision){0};
    }
    out.mass = sqrt(minus) * sqrt(plus);
    out.velocity = out.total_momentum / out.total_energy;
    out.ok = isfinite(out.mass) && out.mass > 0.0 && fabs(out.velocity) < 1.0;
    return out;
}
