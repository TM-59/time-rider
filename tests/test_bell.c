/* Bell's spaceships (handbook S41) against closed forms. Expectations and tolerances are fixed
 * before the model is written; every comparison is written so that NaN fails. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/bell.h"

static int failures;
#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            (void)printf("FAIL line %d: %s\n", __LINE__, #condition);                              \
            failures++;                                                                            \
        }                                                                                          \
    } while (0)

/* The ship after the launch-frame time t, in steps of 0.01. */
typedef struct {
    double accel, place;
} Start;

static BellShip launched(Start start, double t)
{
    BellShip ship = {start.accel, 0.0, start.place, 0.0};
    int steps = (int)lround(t / 0.01);
    for (int k = 0; k < steps; k++) {
        bell_fly(&ship, 0.01);
    }
    return ship;
}

static void test_worldline(void)
{
    for (int i = 1; i <= 3; i++) {
        double accel = 0.5 * i;
        BellShip ship = launched((Start){accel, 0.7}, 4.0);
        CHECK(fabs(ship.t - 4.0) <= 1e-9);
        CHECK(fabs(ship.celerity - 4.0 * accel) <= 1e-9);
        CHECK(fabs(ship.x - 0.7 - (sqrt(1.0 + 16.0 * accel * accel) - 1.0) / accel) <= 1e-9);
    }
}

/* Two ships with the same engine: the launch frame sees the gap L for ever, the rear ship sees
 * gamma L + (sqrt(1 + (a L sinh)^2) - 1) / a. */
static void test_ships_draw_apart(void)
{
    const double gaps[] = {0.1, 0.5, 2.0};
    for (int i = 0; i < 3; i++) {
        for (int k = 0; k <= 4; k++) {
            BellShip rear = launched((Start){1.0, 0.0}, k),
                     front = launched((Start){1.0, gaps[i]}, k);
            double u = gaps[i] * k;
            CHECK(fabs(front.x - rear.x - gaps[i]) <= 1e-9);
            CHECK(rear.t == front.t && fabs(rear.t - k) <= 1e-9);
            double want = gaps[i] * sqrt(1.0 + k * k) + sqrt(1.0 + u * u) - 1.0;
            CHECK(fabs(bell_distance((const BellShip[]){rear, front}) / want - 1.0) <= 1e-9);
        }
    }
}

static void test_string_stretches_by_gamma(void)
{
    for (int k = 1; k <= 6; k++) {
        double t = 0.5 * k, gamma = sqrt(1.0 + t * t);
        const BellPair coarse = {1.0, 0.5, 1000}, fine = {1.0, 0.5, 2000};
        double strain = bell_string(&fine, t) / 0.5 - 1.0;
        CHECK(fabs(strain / (gamma - 1.0) - 1.0) <= 0.005);
        /* What is left comes from the finite pieces and halves with them. */
        double left = bell_string(&coarse, t) / 0.5 - gamma,
               half = bell_string(&fine, t) / 0.5 - gamma;
        CHECK(fabs(left / half / 2.0 - 1.0) <= 0.02);
        (void)printf("t %.1f: strain %.6f, gamma - 1 = %.6f\n", t, strain, gamma - 1.0);
    }
}

static void test_break_time(void)
{
    const BellPair pair = {1.0, 0.5, 2000};
    const double strains[] = {0.05, 0.2, 1.0};
    for (int i = 0; i < 3; i++) {
        double g = 1.0 + strains[i], t = bell_break(&pair, strains[i]);
        (void)printf("strain %.2f: breaks at %.6f, sqrt(g^2 - 1) = %.6f\n", strains[i], t,
                     sqrt(g * g - 1.0));
        CHECK(fabs(t / sqrt(g * g - 1.0) - 1.0) <= 0.005);
    }
}

static void test_rigid_pair_keeps_its_distance(void)
{
    const BellPair pair = {1.0, 0.5, 1};
    CHECK(fabs(bell_rigid(&pair) - 2.0 / 3.0) <= 1e-12);
    for (int k = 1; k <= 4; k++) {
        BellShip rear = launched((Start){1.0, 0.0}, k),
                 front = launched((Start){bell_rigid(&pair), 0.5}, k);
        CHECK(fabs(bell_distance((const BellShip[]){rear, front}) / 0.5 - 1.0) <= 1e-9);
        CHECK(front.x - rear.x < 0.5 - 0.01); /* contracted in the launch frame */
    }
}

static void test_invalid_pairs(void)
{
    const BellPair good = {1.0, 0.5, 10}, back = {-1.0, 0.5, 10}, closed = {1.0, 0.0, 10},
                   none = {1.0, 0.5, 0};
    /* A refusal counts only when a good pair is accepted. */
    int accepted = fabs(bell_string(&good, 0.0) - 0.5) <= 1e-12;
    CHECK(accepted && isnan(bell_string(&back, 1.0)) && isnan(bell_string(&closed, 1.0)));
    CHECK(accepted && isnan(bell_string(&none, 1.0)) && isnan(bell_string(&good, -1.0)));
    CHECK(accepted && isnan(bell_break(&good, 0.0)) && isnan(bell_rigid(&back)));
}

int main(void)
{
    test_worldline();
    test_ships_draw_apart();
    test_string_stretches_by_gamma();
    test_break_time();
    test_rigid_pair_keeps_its_distance();
    test_invalid_pairs();
    (void)printf("bell: %d failure(s)\n", failures);
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
