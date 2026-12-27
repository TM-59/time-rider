# 11. Light near a star: redshift

[Back to the index](README.md)

## S42 — Light that climbs is reddened: z ≈ GM/(rc²)

**Statement.** Light sent from the radius $r_1$ and received at $r_2$ by people at rest there arrives with its wavelength longer by the factor $1+z$, in units $G=c=1$

$$1+z=\sqrt{\frac{1-2M/r_2}{1-2M/r_1}}\;,\qquad z\approx\frac M{r_1}-\frac M{r_2}\quad(M\ll r_1).$$

From the surface of the Sun to the Earth $z=2.1\times10^{-6}$, as if the Sun went away at 0.63 km/s; downwards the light turns bluer. The same star bends a ray that passes it at the distance $b$ by $4M/b$; that is S24, and the control below shows both.

**Assumptions and where they break.** A star that does not rotate or change, observers held at rest. Nobody can rest at $r\le2M$: $z$ grows without bound as the source comes near it. The weak formula is short by the share $\tfrac32M/r_1$. Real lines from the Sun also carry the Doppler shift of its moving gas, which is of the same size.

**Derivation.** Nothing changes with time, so two crests need the same time $t$ for the way and arrive as far apart in $t$ as they were sent; the clocks of S26 count that interval at the rates $\sqrt{1-2M/r}$, and their ratio is $1+z$. The program takes another way, Einstein's of 1907: a person at rest at $r$ feels the weight $g=M/(r^2\sqrt{1-2M/r})$, just as in a lift that accelerates with $g$. While light climbs a floor of the height $h$ the lift gains the speed $gh$, and the light loses that share of its frequency. The floors add up to $\ln(1+z)=\int g\,dh$ with $dh=dr/\sqrt{1-2M/r}$, which gives the ratio of the clocks.

Sources: A. Einstein, _Jahrbuch der Radioaktivität und Elektronik_ 4 (1907) 411; J. B. Hartle, _Gravity_ (Addison-Wesley, 2003), sections 6.2 and 9.2.

![Redshift for light that leaves for far away against the radius it comes from: the ladder of floors lies on the ratio of the clocks, the weak formula is below](figures/redshift.svg)

![Deflection times b over 4M for rays followed past the star: it comes down to 1 for distant rays](figures/starlight-bend.svg)

**Code.** `starlight_redshift` (the ladder), `starlight_clocks`, `starlight_weak` and `starlight_ray` (a ray of S24 followed with `geo_step`) in `src/starlight.c`. `./time-rider --starlight` sends a ray past a heavy star.

**Tests.** `tests/test_starlight.c`. `test_ladder_is_the_clocks`: five climbs, from 2.2 to a million $M$ and one of them downwards, agree within ${}10^{-6}$ with 20000 floors. `test_weak_field`: $z$ lies above $M/r$ by at most $2M/r$ of it for $r$ = 100, 1000 and 100000 $M$, and the Sun's value is 0.633 km/s within 0.5 %. `test_second_order`: floors of half the height leave a quarter of the error within 5 %. `test_bending`: rays with $b$ = 50 to 10000 $M$ leave $4M/b$ by less than one and a half times its next term, $\tfrac{15\pi}{16}M/b$; without a star the ray stays straight, and at $b=5M$ it is swallowed (S23). `test_refusals` checks the refusals. Measured: `redshift-sun`, `redshift-3` and `starlight-bend`.
