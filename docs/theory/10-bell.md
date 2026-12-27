# 10. Bell's spaceships: the string that snaps

[Back to the index](README.md)

## S41 — Equal engines draw the ships apart: the string is stretched by γ

**Statement.** Two ships rest at a distance $L$, tied by a thin string, and start at the same moment with the same constant proper acceleration $a$. In the launch frame they have the same speed at every moment, so the distance there stays $L$. The string has to cover this distance while it moves, so its rest length must be

$$L_0(t)=\gamma(t)\,L,\qquad\gamma(t)=\sqrt{1+(at)^2},$$

a strain of $\gamma-1$. A string that stands the strain $s$ breaks at $t=\sqrt{(1+s)^2-1}/a$. In the frame of the rear ship the front one is even farther away,

$$D=\gamma L+\frac{\sqrt{1+(aL\,\gamma v)^2}-1}a .$$

Only a front ship with the smaller acceleration $a/(1+aL)$ keeps its distance; then the pair contracts in the launch frame (S05).

**Assumptions and where they break.** The string is so light that it does not pull the ships, and each point of it is carried with the same acceleration as the ships. A real string that is held at its ends only lets a wave of tension run along it first and stretches unevenly. Units $c=1$, one dimension.

**Derivation.** Each point of the string has the worldline $x=x_0+(\sqrt{1+(at)^2}-1)/a$. Neighbours $dx$ apart move with the same speed at the same launch time, so by the Lorentz contraction (S05) their distance at rest is $\gamma\,dx$, and the sum is $\gamma L$. For the ships themselves the moment that is simultaneous for the rear ship lies later on the front ship's worldline, at a rapidity higher by $\operatorname{asinh}(aL\,\gamma v)$: the front ship is then faster, which adds the second term of $D$. The program uses none of these formulas: it flies the points step by step, looks for the event on the neighbour's worldline that has the same time in the frame of the rear one, and adds up the distances of the pieces.

Sources: E. Dewan and M. Beran, "Note on stress effects due to relativistic contraction", _American Journal of Physics_ 27 (1959) 517; J. S. Bell, "How to teach special relativity" (1976), in _Speakable and Unspeakable in Quantum Mechanics_ (Cambridge University Press, 1987), chapter 9.

![Lengths against launch time for a = 1 and L = 0.5: 0.5 in the launch frame, growing with γ for the string, growing faster between the ships, constant for the rigid pair](figures/bell-lengths.svg)

![Time of the break against the strain the string stands: flown and from the formula](figures/bell-break.svg)

**Code.** `bell_fly`, `bell_distance`, `bell_string`, `bell_break` and `bell_rigid` in `src/bell.c`. `./time-rider --bell` flies the ships until the string snaps.

**Tests.** `tests/test_bell.c`. `test_worldline`: place and speed after 4 units of time within ${}10^{-9}$ of the hyperbola for three accelerations. `test_ships_draw_apart`: the launch frame sees $L$ and the rear ship sees $D$, both within ${}10^{-9}$, for three gaps up to $t=4$. `test_string_stretches_by_gamma`: with 2000 pieces the strain is within 0.5 % of $\gamma-1$ up to $t=3$, and what is left halves with the pieces within 2 %. `test_break_time`: strings that stand 5 %, 20 % and 100 % break within 0.5 % of the formula. `test_rigid_pair_keeps_its_distance`: within ${}10^{-9}$. `test_invalid_pairs` checks the refusals. Measured: `bell-strain`, `bell-ships` and `bell-break`.
