/* Light climbing out of the field of a star and passing it (handbook S42 and S24). Expectations and
 * tolerances are fixed before the model is written; every comparison is written so that NaN fails.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/starlight.h"

static int failures;
#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            (void)printf("FAIL line %d: %s\n", __LINE__, #condition);                              \
            failures++;                                                                            \
        }                                                                                          \
    } while (0)

static const double pi = 3.14159265358979323846;

/* The ladder of small lifts against the two clocks, also deep in the field and downwards. */
static void test_ladder_is_the_clocks(void)
{
    const double pairs[][2] = {{2.5, 4.0}, {3.0, 1000.0}, {10.0, 20.0}, {1000.0, 1e6}, {50.0, 2.2}};
    for (int i = 0; i < 5; i++) {
        const StarlightClimb climb = {1.0, pairs[i][0], pairs[i][1], 20000};
        double z = starlight_redshift(&climb), want = starlight_clocks(&climb);
        double direct = sqrt((1.0 - 2.0 / pairs[i][1]) / (1.0 - 2.0 / pairs[i][0])) - 1.0;
        (void)printf("from %g to %g: z = %.9g, clocks %.9g\n", pairs[i][0], pairs[i][1], z, want);
        CHECK(fabs(want - direct) <= 1e-12 * (1.0 + fabs(direct)));
        CHECK(fabs(z - want) <= 1e-6 * fabs(want));
    }
}

/* The weak formula misses z by the order M/r: exactly z = x + 3 x^2 / 2 with x = M/r to infinity.
 */
static void test_weak_field(void)
{
    const double radii[] = {100.0, 1000.0, 1e5};
    for (int i = 0; i < 3; i++) {
        const StarlightClimb climb = {1.0, radii[i], 1e12, 20000};
        double z = starlight_redshift(&climb), weak = starlight_weak(&climb);
        CHECK(fabs(weak * radii[i] - 1.0) <= 1e-6);
        CHECK(fabs(z / weak - 1.0) <= 2.0 / radii[i]);
        CHECK(z > weak);
    }
    /* The Sun: M = 1.4766 km, R = 695700 km; seen from the Earth 2.113e-6, like a speed of 0.633
     * km/s. */
    const StarlightClimb sun = {1.4766, 695700.0, 1.495979e8, 20000};
    CHECK(fabs(starlight_redshift(&sun) * 299792.458 / 0.633 - 1.0) <= 0.005);
}

static void test_second_order(void)
{
    const StarlightClimb coarse = {1.0, 3.0, 30.0, 50}, fine = {1.0, 3.0, 30.0, 100};
    double want = starlight_clocks(&coarse);
    double ratio = (starlight_redshift(&coarse) - want) / (starlight_redshift(&fine) - want);
    (void)printf("error ratio for floors of half the height %.3f\n", ratio);
    CHECK(fabs(ratio / 4.0 - 1.0) <= 0.05);
}

static void test_bending(void)
{
    const double aims[] = {50.0, 200.0, 1000.0, 1e4};
    static StarlightPoint points[2000];
    for (int i = 0; i < 4; i++) {
        double b = aims[i], bend = NAN;
        const StarlightBeam beam = {1.0, b, 1000.0 * b, 0.1 * b};
        CHECK(starlight_ray(&beam, points, 2000, &bend) > 100);
        (void)printf("aim %g: bend %.8g, 4M/b = %.8g\n", b, bend, 4.0 / b);
        CHECK(fabs(bend * b / 4.0 - 1.0) <= 1.5 * 15.0 * pi / 16.0 / b + 1e-5);
        CHECK(fabs(points[0].y - b) <= 1e-6 * b && points[0].x < 0.0);
    }
    /* Without the star the ray stays on its line, and close to a heavy one it is swallowed. */
    double bend = NAN;
    const StarlightBeam empty = {0.0, 5.0, 5000.0, 1.0}, close = {1.0, 5.0, 5000.0, 1.0};
    int used = starlight_ray(&empty, points, 2000, &bend);
    CHECK(used > 100 && fabs(bend) <= 1e-7);
    CHECK(used > 100 && points[used - 1].x > 100.0 && fabs(points[used - 1].y - 5.0) <= 1e-3);
    CHECK(starlight_ray(&close, points, 2000, &bend) > 100 && isnan(bend));
}

static void test_refusals(void)
{
    const StarlightClimb good = {1.0, 3.0, 5.0, 100}, hole = {1.0, 2.0, 5.0, 100},
                         none = {1.0, 3.0, 5.0, 0};
    double bend = 0.0;
    StarlightPoint point;
    const StarlightBeam beam = {1.0, 50.0, 40.0, 1.0}, back = {1.0, -50.0, 400.0, 1.0};
    /* A refusal counts only when a good climb is accepted. */
    int accepted = starlight_redshift(&good) > 0.0;
    CHECK(accepted && isnan(starlight_redshift(&hole)) && isnan(starlight_clocks(&hole)));
    CHECK(accepted && isnan(starlight_redshift(&none)) && isnan(starlight_weak(&hole)));
    CHECK(accepted && starlight_ray(&beam, &point, 1, &bend) == -1);
    CHECK(accepted && starlight_ray(&back, &point, 1, &bend) == -1);
}

int main(void)
{
    test_ladder_is_the_clocks();
    test_weak_field();
    test_second_order();
    test_bending();
    test_refusals();
    (void)printf("starlight: %d failure(s)\n", failures);
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
