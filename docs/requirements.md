# Requirements (time-rider)

Taken from the current code and tests; the limits come from the README Tests section and the test programs.
The `make check` trace collects only CTest testcases (`tests/ctest/CMakeLists.txt`) named with an ID below (M61).
The mapping is a declared name, not a proof that the requirement is met.

## REQ-special-relativity

Hyperbolic motion in closed form (1e-9), the worldline on the hyperbola, time dilation at γ = 2, boosts preserve the interval,
velocity addition stays below c, the flip-and-burn trip stops at rest on the target; the browser adapter moves bit for bit
like the Rocket API over 1,800 steps.
Tests: `test_relativity`, `test_rider`.

## REQ-black-hole-orbits

Schwarzschild orbits: circular orbits, the innermost stable orbit at 6M, light capture below 3√3 M, light bending and the
periapsis turn against the quadrature/elliptic integral (1e-9), fourth-order convergence, Newton's limit.
Tests: `test_schwarzschild`.

## REQ-aberration

The view from the window: known aberration and Doppler values, β → 0 is the identity, composition like velocity addition,
the whole sky still 4π, the black body seen at D T.
Tests: `test_aberration`.

## REQ-twins

The twin paradox with a turnaround (`src/twin.c`): Earth's time, the traveller's integrated proper time and their difference
within 1e-6 of the closed forms for four cruise speeds and three coasts; the traveller comes home at rest.
Tests: `test_twin`.

## REQ-thomas

Thomas precession (`src/thomas.c`): the spin's angle after one and three revolutions within 1e-6 of −2π(γ − 1) times the turns
for five speeds, its length kept, and the slow limit −πv².
Tests: `test_thomas`.

## REQ-courier

The story layer: Burn is `rocket_step` at 1 g bit for bit, scene order, every scene number, heavy scenes without a banner,
each choice trades one outcome for another, and the representative `docs/narrative/` rows byte for byte.
Tests: `test_courier`, `story_bench --check`.

## REQ-collisions

Invariant mass in a perfectly inelastic collision (`src/collision.c`): textbook values M = 20, E = 25 and p = -15,
and 975 input-velocity/observer-boost combinations agree with the independent scalar-product formula within 1e-12
absolute mass error. Comoving masses add, a fixed-target pair has M = sqrt(288), and outgoing four-momentum is conserved.
Tests: `test_collision`.

## REQ-bell

Bell's spaceships (`src/bell.c`): the string between two ships with equal proper acceleration is stretched by γ within 0.5 %, breaks at the
time √((1 + s)² − 1)/a within 0.5 %, the ships' distance matches the closed form within 1e-9, and the rigid pair keeps it.
Tests: `test_bell`.

## REQ-starlight

Gravitational redshift and bending (`src/starlight.c`): the redshift added up floor by floor agrees with the ratio of two resting
clocks within 1e-6, with M/r in a weak field, and the Sun's value within 0.5 %; rays followed past the star are bent by 4M/b.
Tests: `test_starlight`.
