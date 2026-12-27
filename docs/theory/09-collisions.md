# 9. Invariant mass in collisions

[Back to the index](README.md)

## S40 — The mass of a system is the norm of its total four-momentum

**Statement.** In units $c = 1$, two particles have $E_i = m_i\gamma_i$ and $p_i = E_i v_i$. Their system mass is

$$
M^2 = (E_1 + E_2)^2 - (p_1 + p_2)^2
= m_1^2 + m_2^2 + 2m_1m_2\gamma_1\gamma_2(1-v_1v_2).
$$

Every inertial observer obtains the same $M$. If the particles stick together without radiation, the outgoing particle has this mass and velocity $V = (p_1+p_2)/(E_1+E_2)$. In the centre-of-momentum frame $M = E_1+E_2$; relative kinetic energy becomes internal energy, so $M$ can exceed $m_1+m_2$ even before impact.

**Assumptions and limits.** Flat spacetime, one spatial dimension, positive finite rest masses and subluminal input velocities. A perfectly inelastic collision in an isolated system retains all energy; no emitted radiation, binding-energy escape or collision microphysics is modelled. Photons are outside this velocity-based interface. Floating-point subtraction loses precision for extreme boosts: the $10^{-12}$ absolute mass check covers the documented finite grid, not arbitrarily large Lorentz factors.

**Derivation.** Add the incoming four-momenta, then transform each to an observer moving at $b$: $E_i' = \gamma_b(E_i-bp_i)$, $p_i' = \gamma_b(p_i-bE_i)$. Expanding the total norm cancels the cross terms and uses $\gamma_b^2(1-b^2)=1$, proving invariance. Expanding the unboosted norm instead gives the independent scalar-product formula above. Conservation identifies the sum with the outgoing four-momentum; dividing its spatial by its time component gives $V$.

Source: Edwin F. Taylor and John Archibald Wheeler, _Spacetime Physics_, 2nd ed. (1992), [section 8.3, Mass of a System of Particles](https://phys.libretexts.org/Bookshelves/Relativity/Spacetime_Physics_%28Taylor_and_Wheeler%29/08%3A_Collide._Create._Annihilate./8.03%3A_Mass_of_a_System_of_Particles) (consulted 2026-12-27). Its example has two masses of 8 at $v = \pm 0.6$, giving $E = 20$, $p = 0$, $M = 20$; boosting by $0.6$ gives $E' = 25$, $p' = -15$, still $M = 20$.

![System mass stays 20 as the observer boost changes; the total energy varies](figures/collision-boost.svg)

**Code.** `collision_pair` in `src/collision.c` boosts each particle, adds its energy and momentum, and computes $M = \sqrt{E-p}\sqrt{E+p}$ from those sums. `./time-rider --collisions` changes the incoming speed and observer boost and smashes the particles into the composite. This terminal-only experiment follows the twins and Thomas views; it has no browser adapter.

**Tests.** `test_textbook_collision` in `tests/test_collision.c` fixes $M=20$, $E'=25$, $p'=-15$, $V=-0.6$ within $10^{-12}$ absolute. `test_frame_invariance` compares both to the scalar-product formula and to the unboosted mass for all 975 combinations: masses 8 and 3, each velocity in $\{-0.9,-0.6,0,0.6,0.9\}$, observer boosts from $-0.95$ to $0.95$ in steps of $0.05$, with $10^{-12}$ absolute mass tolerance. It also reconstructs the outgoing energy and momentum within $10^{-10}$ absolute. `test_comoving_and_fixed_target` checks $M=11$ for comoving masses 8 and 3, $M=\sqrt{288}$ for a fixed target, and zero momentum in its COM frame. `test_invalid_inputs` rejects nonfinite and unphysical inputs and overflow; comparisons fail on NaN.
