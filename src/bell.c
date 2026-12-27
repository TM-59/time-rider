#include "bell.h"

#include <math.h>

/* Not implemented yet: nothing moves and every length is NaN, so every check against theory fails. */
void bell_fly(BellShip *ship, double dt) { ship->t += 0.0 * dt; }
double bell_distance(const BellShip *ship, const BellShip *other) { return NAN * (ship->x - other->x); }
double bell_string(const BellPair *pair, double t) { return NAN * pair->gap * t; }
double bell_break(const BellPair *pair, double strain) { return NAN * pair->gap * strain; }
double bell_rigid(const BellPair *pair) { return NAN * pair->gap; }
