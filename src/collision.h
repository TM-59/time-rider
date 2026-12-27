#ifndef COLLISION_H
#define COLLISION_H

/* S40: two massive particles in 1+1 dimensions, c = 1. The observer moves at `boost`
 * relative to the frame in which the incoming velocities v1 and v2 are specified.
 * A perfectly inelastic collision retains all energy as one composite particle. */
typedef struct {
    double energy[2], momentum[2];
    double total_energy, total_momentum, mass, velocity;
    int ok;
} Collision;

/* Positive finite masses, finite |v1|, |v2|, |boost| < 1; ok = 0 for invalid inputs
 * or unrepresentable results. Mass is computed from the boosted total four-momentum. */
Collision collision_pair(double m1, double v1, double m2, double v2, double boost);

#endif
