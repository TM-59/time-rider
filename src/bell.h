#ifndef BELL_H
#define BELL_H

/* Bell's spaceships (handbook S41), c = 1: ships that start from rest in the launch frame and keep
 * a constant proper acceleration. */
typedef struct {
    double accel;    /* proper acceleration */
    double t, x;     /* the event in the launch frame */
    double celerity; /* gamma v */
} BellShip;

/* Advances the ship by the launch-frame time `dt` (which may be negative) with one RK4 step. */
void bell_fly(BellShip *ship, double dt);

/* Distance of `other` in the frame in which `ship` is at rest at this moment: the event on the
 * other worldline that is simultaneous there is searched by flying the other ship. NaN if there is
 * none. */
double bell_distance(const BellShip *ship, const BellShip *other);

typedef struct {
    double accel, gap; /* of the rear ship; distance in the launch frame at t = 0 */
    int pieces;        /* of the string between the ships */
} BellPair;

/* Rest length of the string at the launch-frame time t: every point of it accelerates like the
 * ships, and each piece is measured in the frame of its rear end. NaN for a bad pair or time. */
double bell_string(const BellPair *pair, double t);

/* Launch-frame time at which the string is (1 + strain) times its first length. NaN if refused. */
double bell_break(const BellPair *pair, double strain);

/* The proper acceleration of the front ship that keeps its distance: accel / (1 + accel gap). */
double bell_rigid(const BellPair *pair);

#endif
