/* S40: fixed references and absolute tolerance committed before the model.
 * Taylor & Wheeler, Spacetime Physics, section 8.3: m = 8, v = +/-3/5 gives M = 20. */
#include <float.h>
#include <math.h>
#include <stdio.h>

#include "../src/collision.h"

static int failures;

#define CHECK(cond, ...)                                                                           \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            failures++;                                                                            \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);                                            \
            printf(__VA_ARGS__);                                                                   \
            printf("\n");                                                                          \
        }                                                                                          \
    } while (0)

static void test_textbook_collision(void)
{
    Collision c = collision_pair(8.0, 0.6, 8.0, -0.6, 0.6);
    CHECK(c.ok, "textbook pair refused");
    CHECK(fabs(c.total_energy - 25.0) <= 1e-12, "boosted E %.17g", c.total_energy);
    CHECK(fabs(c.total_momentum + 15.0) <= 1e-12, "boosted p %.17g", c.total_momentum);
    CHECK(fabs(c.mass - 20.0) <= 1e-12, "system M %.17g, want 20", c.mass);
    CHECK(fabs(c.velocity + 0.6) <= 1e-12, "composite v %.17g", c.velocity);
    CHECK(fabs(c.energy[0] - 8.0) <= 1e-12, "comoving particle E %.17g", c.energy[0]);
    CHECK(fabs(c.momentum[0]) <= 1e-12, "comoving particle p %.17g", c.momentum[0]);
}

static void test_frame_invariance(void)
{
    const double speeds[] = {-0.9, -0.6, 0.0, 0.6, 0.9};
    const int count = (int)(sizeof speeds / sizeof speeds[0]);
    enum { BOOST_LIMIT = 19 };
    int compared = 0;
    double worst = 0.0;
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            double u = speeds[i], v = speeds[j];
            /* Independent scalar-product formula in the input frame. */
            double want =
                sqrt(64.0 + 9.0 + 48.0 * (1.0 - u * v) / sqrt((1.0 - u * u) * (1.0 - v * v)));
            Collision rest = collision_pair(8.0, u, 3.0, v, 0.0);
            for (int b = -BOOST_LIMIT; b <= BOOST_LIMIT; b++) {
                Collision c = collision_pair(8.0, u, 3.0, v, b / 20.0);
                double error = fabs(c.mass - want);
                CHECK(c.ok && error <= 1e-12, "u %g v %g boost %g: M %.17g, theory %.17g", u, v,
                      b / 20.0, c.mass, want);
                CHECK(fabs(c.mass - rest.mass) <= 1e-12, "frame changed M by %.17g",
                      c.mass - rest.mass);
                /* Reconstruct the outgoing particle independently: no energy or momentum lost. */
                double energy = c.mass / sqrt(1.0 - c.velocity * c.velocity);
                CHECK(fabs(energy - c.total_energy) <= 1e-10, "outgoing energy mismatch");
                CHECK(fabs(energy * c.velocity - c.total_momentum) <= 1e-10,
                      "outgoing momentum mismatch");
                worst = fmax(worst, error);
                compared++;
            }
        }
    }
    int expected_count = count * count * (2 * BOOST_LIMIT + 1);
    CHECK(compared > 0 && compared == expected_count, "compared %d frames, want %d", compared,
          expected_count);
    printf("collision: %d frame comparisons, worst absolute mass error %.3g\n", compared, worst);
}

static void test_comoving_and_fixed_target(void)
{
    Collision same = collision_pair(8.0, 0.6, 3.0, 0.6, -0.4);
    CHECK(same.ok && fabs(same.mass - 11.0) <= 1e-12, "comoving M %.17g", same.mass);
    Collision target = collision_pair(8.0, 0.6, 8.0, 0.0, 0.0);
    CHECK(target.ok && fabs(target.mass - sqrt(288.0)) <= 1e-12, "fixed target M %.17g",
          target.mass);
    Collision com = collision_pair(8.0, 0.6, 8.0, 0.0, 1.0 / 3.0);
    CHECK(com.ok && fabs(com.total_momentum) <= 1e-12, "COM momentum %.17g", com.total_momentum);
    CHECK(fabs(com.total_energy - com.mass) <= 1e-12, "COM energy differs from M");
}

static void test_invalid_inputs(void)
{
    const double invalid[] = {-INFINITY, -1.0, 1.0, INFINITY, NAN};
    for (size_t i = 0; i < sizeof invalid / sizeof invalid[0]; i++) {
        CHECK(!collision_pair(1.0, invalid[i], 1.0, 0.0, 0.0).ok, "bad v1 accepted");
        CHECK(!collision_pair(1.0, 0.0, 1.0, invalid[i], 0.0).ok, "bad v2 accepted");
        CHECK(!collision_pair(1.0, 0.0, 1.0, 0.0, invalid[i]).ok, "bad boost accepted");
    }
    const double masses[] = {0.0, -1.0, INFINITY, NAN};
    for (size_t i = 0; i < sizeof masses / sizeof masses[0]; i++) {
        CHECK(!collision_pair(masses[i], 0.0, 1.0, 0.0, 0.0).ok, "bad m1 accepted");
        CHECK(!collision_pair(1.0, 0.0, masses[i], 0.0, 0.0).ok, "bad m2 accepted");
    }
    CHECK(!collision_pair(DBL_MAX, 0.9, DBL_MAX, -0.9, 0.0).ok, "overflow accepted");
}

int main(void)
{
    test_textbook_collision();
    test_frame_invariance();
    test_comoving_and_fixed_target();
    test_invalid_inputs();
    if (failures) {
        printf("%d failure(s)\n", failures);
        return 1;
    }
    puts("collision: all tests passed");
    return 0;
}
