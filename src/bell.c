#include "bell.h"

#include <math.h>

static double speed(double celerity) { return celerity / sqrt(1.0 + celerity * celerity); }

void bell_fly(BellShip *ship, double dt)
{
    /* The momentum per mass grows evenly in the launch frame; the place is its speed added up (RK4
     * of a rate that depends on t only, Simpson's rule). */
    double end = ship->celerity + ship->accel * dt;
    double half = ship->celerity + 0.5 * ship->accel * dt;
    ship->x += dt / 6.0 * (speed(ship->celerity) + 4.0 * speed(half) + speed(end));
    ship->celerity = end;
    ship->t += dt;
}

/* `ship` flown on by dt in short steps. */
static BellShip flown(BellShip ship, double dt)
{
    int steps = (int)fmin(ceil(fabs(dt * ship.accel) / 0.01) + 1.0, 100000.0);
    for (int k = 0; k < steps; k++) {
        bell_fly(&ship, dt / steps);
    }
    return ship;
}

double bell_distance(const BellShip ships[2])
{
    const BellShip *ship = &ships[0];
    double v = speed(ship->celerity), gamma = sqrt(1.0 + ship->celerity * ship->celerity);
    BellShip there = ships[1];
    for (int k = 0; k < 60; k++) {
        /* Time of the other ship in this frame, gamma (dt - v dx), must be zero (Newton's method).
         */
        double late = there.t - ship->t - v * (there.x - ship->x);
        double step = -late / (1.0 - v * speed(there.celerity));
        there = flown(there, step);
        if (fabs(step) <= 1e-13 * (1.0 + fabs(there.t))) {
            return gamma * fabs(there.x - ship->x - v * (there.t - ship->t));
        }
    }
    return NAN;
}

static int valid(const BellPair *pair)
{
    return isfinite(pair->accel) && pair->accel > 0.0 && isfinite(pair->gap) && pair->gap > 0.0 &&
           pair->pieces > 0;
}

/* The string between two neighbours of the string that have flown to `rear`. All pieces are alike.
 */
static double measured(const BellPair *pair, const BellShip *rear)
{
    BellShip front = *rear;
    front.x += pair->gap / pair->pieces;
    return pair->pieces * bell_distance((const BellShip[]){*rear, front});
}

double bell_string(const BellPair *pair, double t)
{
    if (!valid(pair) || !isfinite(t) || t < 0.0) {
        return NAN;
    }
    BellShip rear = flown((BellShip){pair->accel, 0.0, 0.0, 0.0}, t);
    return measured(pair, &rear);
}

double bell_break(const BellPair *pair, double strain)
{
    if (!valid(pair) || !isfinite(strain) || strain <= 0.0) {
        return NAN;
    }
    double limit = (1.0 + strain) * pair->gap, dt = 0.01 / pair->accel;
    BellShip rear = {pair->accel, 0.0, 0.0, 0.0}, before = rear;
    for (int k = 0; k < 1000000 && measured(pair, &rear) < limit; k++) {
        before = rear;
        bell_fly(&rear, dt);
    }
    double low = 0.0, high = dt;
    for (int k = 0; k < 50; k++) {
        double middle = 0.5 * (low + high);
        BellShip trial = before;
        bell_fly(&trial, middle);
        if (measured(pair, &trial) < limit) {
            low = middle;
        } else {
            high = middle;
        }
    }
    return before.t + low;
}

double bell_rigid(const BellPair *pair)
{
    return valid(pair) ? pair->accel / (1.0 + pair->accel * pair->gap) : NAN;
}
