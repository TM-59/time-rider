#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#include "bell.h"
#include "collision.h"
#include "gif.h"
#include "orbit.h"
#include "relativity.h"
#include "render.h"
#include "skyview.h"
#include "starlight.h"
#include "svg.h"
#include "thomas.h"
#include "twin.h"

#define DEST 4.2
#define TRAIL 600

/* Flip-and-burn trip to a star 4.2 ly away at 1 g, logged as CSV and SVG charts. */
static int headless(const char *dir)
{
    double a = ONE_G, half_tau = acosh(1.0 + a * DEST / 2.0) / a;
    enum { N = 400 };
    static float tau[2 * N + 1], v[2 * N + 1], gam[2 * N + 1], t[2 * N + 1], x[2 * N + 1];
    Rocket r = {0, 0, 0, 0};
    char path[512];
    (void)snprintf(path, sizeof path, "%s/run.csv", dir);
    FILE *csv = fopen(path, "w");
    if (!csv) {
        return 1;
    }
    (void)fprintf(csv, "tau,t,x,v,gamma\n");
    for (int k = 0; k <= 2 * N; k++) {
        tau[k] = (float)r.tau;
        t[k] = (float)r.t;
        x[k] = (float)r.x;
        v[k] = (float)velocity(&r);
        gam[k] = (float)lorentz_gamma(&r);
        (void)fprintf(csv, "%.4f,%.4f,%.4f,%.5f,%.4f\n", r.tau, r.t, r.x, v[k], gam[k]);
        if (k < 2 * N) {
            rocket_step(&r, k < N ? a : -a, half_tau / N);
        }
    }
    int bad = ferror(csv) != 0;
    if (fclose(csv) || bad) {
        return 1;
    }
    int n = 2 * N + 1;
    (void)snprintf(path, sizeof path, "%s/velocity.svg", dir);
    Series sv[] = {{"v / c", v, "#1f77b4"}};
    if (svg_plot(path,
                 (PlotLabels){"Velocity during a 1 g flip-and-burn trip to 4.2 ly",
                              "proper time [yr]", "v / c"},
                 tau, n, sv, 1)) {
        return 1;
    }
    (void)snprintf(path, sizeof path, "%s/gamma.svg", dir);
    Series sg[] = {{"gamma", gam, "#d62728"}};
    if (svg_plot(path, (PlotLabels){"Lorentz factor", "proper time [yr]", "gamma"}, tau, n, sg,
                 1)) {
        return 1;
    }
    (void)snprintf(path, sizeof path, "%s/clocks.svg", dir);
    Series sc[] = {{"coordinate time t [yr]", t, "#2ca02c"},
                   {"proper time tau [yr]", tau, "#9467bd"}};
    if (svg_plot(path,
                 (PlotLabels){"Two clocks: Earth frame vs traveller", "proper time [yr]", "years"},
                 tau, n, sc, 2)) {
        return 1;
    }
    (void)snprintf(path, sizeof path, "%s/worldline.svg", dir);
    Series sw[] = {{"t [yr]", t, "#ff7f0e"}};
    if (svg_plot(path, (PlotLabels){"Worldline (t vs x)", "x [ly]", "t [yr]"}, x, n, sw, 1)) {
        return 1;
    }
    printf("arrived at %.3f ly: %.2f yr on board, %.2f yr on Earth\n", r.x, r.tau, r.t);
    return 0;
}

static int snapshot(void)
{
    Rocket r = {0, 0, 0, 0};
    Rocket trail[TRAIL];
    int n = 0;
    for (int k = 0; k < 300; k++) {
        rocket_step(&r, ONE_G, 0.01);
        if (k % 10 == 0 && n < TRAIL) {
            trail[n++] = r;
        }
    }
    static char buf[RENDER_COLS * RENDER_ROWS * 4];
    if (!render_frame(&r, (RenderTrail){trail, n}, DEST, buf, sizeof buf)) {
        return 1;
    }
    (void)fputs(buf, stdout);
    return 0;
}

static int gif_colour(char c)
{
    if (c == '#') {
        return 2;
    }
    if (c == '@') {
        return 3;
    }
    if (c == '.') {
        return 4;
    }
    if (c == '/' || c == '\\') {
        return 5;
    }
    return 1;
}

/* Scripted 1 g flip-and-burn trip to the star as an animated GIF. */
static int gif_demo(const char *path)
{
    double a = ONE_G, half_tau = acosh(1.0 + a * DEST / 2.0) / a;
    enum { FRAMES = 100 };
    unsigned char pal[GIF_COLOURS][3] = {{8, 10, 24},    {235, 235, 235}, {255, 205, 60},
                                         {255, 120, 90}, {95, 110, 150},  {110, 120, 175}};
    const int scale = 3, cw = RENDER_COLS * 6 * scale, ch = RENDER_ROWS * 9 * scale;
    static unsigned char px[RENDER_COLS * 6 * 3 * RENDER_ROWS * 9 * 3];
    static char buf[RENDER_COLS * RENDER_ROWS * 4];
    static Rocket trail[TRAIL];
    Rocket r = {0, 0, 0, 0};
    int tlen = 0;
    Gif *g = gif_open(path, cw, ch, pal, 6);
    if (!g) {
        return 1;
    }
    for (int k = 0; k <= FRAMES; k++) {
        if (tlen < TRAIL) {
            trail[tlen++] = r;
        }
        render_frame(&r, (RenderTrail){trail, tlen}, DEST, buf, sizeof buf);
        gif_draw_text(px, cw, ch, buf, scale, gif_colour);
        if (gif_frame(g, px, k == FRAMES ? 250 : 0)) {
            return 1;
        }
        if (k < FRAMES) {
            rocket_step(&r, k < FRAMES / 2 ? a : -a, 2.0 * half_tau / FRAMES);
        }
    }
    if (gif_close(g)) {
        return 1;
    }
    printf("arrived at %.3f ly: %.2f yr on board, %.2f yr on Earth\n", r.x, r.tau, r.t);
    return 0;
}

/* A particle released at 20 M with L = 4.2 M around a black hole: the precessing orbit, Newton's
 * ellipse from the same start, the horizon, the photon sphere and the innermost stable circular
 * orbit, as docs/orbit.svg. */
static int orbit_svg(const char *dir)
{
    enum { ORBITS = 5 };
    static float gx[SO_TRAIL_MAX], gy[SO_TRAIL_MAX], nx[SO_TRAIL_MAX], ny[SO_TRAIL_MAX];
    so_reset(0, 20.0, 4.2);
    while (so_value(SO_APSES) < ORBITS && so_value(SO_STATE) == SO_MOVING) {
        so_step(1);
    }
    int n = (int)so_value(SO_TRAIL);
    for (int i = 0; i < n; i++) {
        gx[i] = (float)so_trail_x(i);
        gy[i] = (float)so_trail_y(i);
        nx[i] = (float)so_ntrail_x(i);
        ny[i] = (float)so_ntrail_y(i);
    }
    XYSeries s[] = {{"general relativity", gx, gy, "#e69f00", n, 0},
                    {"Newton, same start", nx, ny, "#0072b2", n, 1}};
    Ring rings[] = {{"horizon 2M", 2.0, "#111111", 1},
                    {"photon sphere 3M", 3.0, "#cc79a7", 0},
                    {"innermost stable 6M", 6.0, "#009e73", 0}};
    char path[512];
    (void)snprintf(path, sizeof path, "%s/orbit.svg", dir);
    if (svg_xy(path,
               (XYFrame){"Orbit around a black hole: r0 = 20 M, L = 4.2 M (5 turns)", "M", 22.0}, s,
               2, rings, 3)) {
        return 1;
    }
    printf("%d periapses: the orbit turns %.6f rad per lap (elliptic integral %.6f, weak-field 6 "
           "pi M / p %.6f)\n",
           (int)so_value(SO_APSES), so_value(SO_PREC), so_value(SO_PREC_EXACT),
           so_value(SO_PREC_WEAK));
    return 0;
}

/* The whole sky at rest and from a ship at 0.9 c (docs/sky.svg): every catalogue star placed,
 * coloured and sized by the C model, on discs centred on the direction of motion (radius = angle
 * from it / 180 deg). */
static int sky_svg(const char *dir)
{
    const double betas[2] = {0.0, 0.9};
    const int R = 200, top = 70, gap = 70, w = 2 * (2 * R) + 3 * gap, h = top + 2 * R + 110;
    char path[512];
    (void)snprintf(path, sizeof path, "%s/sky.svg", dir);
    FILE *fp = fopen(path, "w");
    if (!fp) {
        return 1;
    }
    (void)fprintf(fp,
                  "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %d %d\" width=\"%d\" "
                  "height=\"%d\" font-family=\"sans-serif\" font-size=\"13\">\n",
                  w, h, w, h);
    (void)fprintf(fp, "<rect width=\"%d\" height=\"%d\" fill=\"#ffffff\"/>\n", w, h);
    (void)fprintf(
        fp,
        "<text x=\"%d\" y=\"28\" font-size=\"17\" font-weight=\"bold\" fill=\"#222\">The whole "
        "sky seen from the ship: at rest and at 0.9 c (600 catalogue stars)</text>\n",
        gap);
    for (int p = 0; p < 2; p++) {
        sv_reset(betas[p]);
        double cx = gap + R + p * (2 * R + gap), cy = top + R;
        (void)fprintf(fp, "<circle cx=\"%.1f\" cy=\"%.1f\" r=\"%d\" fill=\"#0b0e20\"/>\n", cx, cy,
                      R);
        for (int deg = 30; deg < 180; deg += 30) {
            (void)fprintf(
                fp,
                "<circle cx=\"%.1f\" cy=\"%.1f\" r=\"%.1f\" fill=\"none\" stroke=\"#ffffff30\"/>\n",
                cx, cy, R * deg / 180.0);
        }
        for (int i = 0; i < SV_STARS_MAX; i++) {
            double f = sv_star(i, SV_STAR_FLUX_SHIP), size = 0.8 + 1.1 * fmax(0.0, log10(f) + 2.5);
            (void)fprintf(fp,
                          "<circle cx=\"%.2f\" cy=\"%.2f\" r=\"%.2f\" fill=\"rgb(%d,%d,%d)\"/>\n",
                          cx + R * sv_star(i, SV_X), cy - R * sv_star(i, SV_Y), fmin(size, 7.0),
                          (int)(255 * sv_star(i, SV_R)), (int)(255 * sv_star(i, SV_G)),
                          (int)(255 * sv_star(i, SV_B)));
        }
        if (p) {
            (void)fprintf(
                fp,
                "<circle cx=\"%.1f\" cy=\"%.1f\" r=\"%.1f\" fill=\"none\" stroke=\"#f0e442\" "
                "stroke-width=\"2\" stroke-dasharray=\"6 4\"/>\n",
                cx, cy, R * sv_value(SV_HALF_CONE) / 3.14159265358979323846);
        }
        (void)fprintf(fp,
                      "<text x=\"%.1f\" y=\"%d\" text-anchor=\"middle\" font-weight=\"bold\" "
                      "fill=\"#222\">%s</text>\n",
                      cx, top + 2 * R + 26,
                      p ? "beta = 0.9: stars crowd ahead, bluer; behind, sparse and red"
                        : "beta = 0: the sky at rest");
        (void)fprintf(
            fp,
            "<text x=\"%.1f\" y=\"%d\" text-anchor=\"middle\" fill=\"#444\">ahead %d of 600 "
            "stars (expected %.0f)%s</text>\n",
            cx, top + 2 * R + 48, (int)sv_value(SV_FORWARD), sv_value(SV_FORWARD_EXPECTED),
            p ? "; dashed ring: half of all stars" : "");
    }
    (void)fprintf(
        fp,
        "<text x=\"%d\" y=\"%d\" fill=\"#444\">Centre: the direction of motion; rim: straight "
        "behind; rings every 30 deg. Dot size: visible-band flux; colour: the black body at D "
        "T.</text>\n",
        gap, h - 18);
    (void)fprintf(fp, "</svg>\n");
    int bad = ferror(fp) != 0;
    if (fclose(fp) || bad) {
        return 1;
    }
    sv_reset(0.9);
    printf("at 0.9 c: %d of %d stars ahead (expected %.1f); half of them inside %.2f deg; D ahead "
           "%.4f, behind %.4f\n",
           (int)sv_value(SV_FORWARD), SV_STARS_MAX, sv_value(SV_FORWARD_EXPECTED),
           sv_value(SV_HALF_CONE) * 180.0 / 3.14159265358979323846, sv_value(SV_D_AHEAD),
           sv_value(SV_D_BEHIND));
    return 0;
}

static struct termios saved;
static void restore(void)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &saved);
    (void)fputs("\033[?25h", stdout);
}

static int play(void)
{
    if (!isatty(STDIN_FILENO)) {
        (void)fputs("interactive mode needs a terminal; try --snapshot\n", stderr);
        return 1;
    }
    tcgetattr(STDIN_FILENO, &saved);
    struct termios raw = saved;
    raw.c_lflag &= ~((tcflag_t)ICANON | (tcflag_t)ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    if (atexit(restore)) {
        restore();
        return 1;
    }
    (void)fputs("\033[2J\033[?25l", stdout);

    Rocket r = {0, 0, 0, 0};
    static Rocket trail[TRAIL];
    int tlen = 0, head = 0, paused = 0, frame = 0;
    static char buf[RENDER_COLS * RENDER_ROWS * 4];
    struct timespec tick = {0, 40 * 1000000L};
    for (;;) {
        char c;
        double a = 0.0;
        while (read(STDIN_FILENO, &c, 1) == 1) {
            if (c == 'q') {
                return 0;
            }
            if (c == 'w') {
                a = ONE_G;
            }
            if (c == 's') {
                a = -ONE_G;
            }
            if (c == 'p') {
                paused = !paused;
            }
        }
        if (!paused) {
            rocket_step(&r, a, 0.04);
            if (frame++ % 3 == 0) {
                trail[head] = r;
                head = (head + 1) % TRAIL;
                if (tlen < TRAIL) {
                    tlen++;
                }
            }
        }
        render_frame(&r, (RenderTrail){trail, tlen}, DEST, buf, sizeof buf);
        printf("\033[H%s", buf);
        printf("x %.2f ly  v %.4f c  gamma %.2f  on board %.2f yr  Earth %.2f yr   \n", r.x,
               velocity(&r), lorentz_gamma(&r), r.tau, r.t);
        puts("w accelerate  s decelerate (1 g)  p pause  q quit    stop at the # star (4.2 ly)");
        (void)fflush(stdout);
        if (fabs(r.x - DEST) < 0.05 && fabs(velocity(&r)) < 0.05) {
            printf("\nArrived! %.2f yr on board, %.2f yr passed on Earth.\n", r.tau, r.t);
            return 0;
        }
        nanosleep(&tick, NULL);
    }
}

/* One reading of the twin trip: both ages as bars (one # per half year) and the difference. */
static void twins_frame(TwinTrip trip, const char *eol)
{
    TwinAges ages = twin_trip(trip, 1e-3);
    if (!ages.ok) {
        return;
    }
    static const char bar[] = "############################################################";
    int earth = (int)lround(2.0 * ages.earth), away = (int)lround(2.0 * ages.traveller);
    printf("cruise %.2f c   coast %.0f yr each way   1 g%s", trip.cruise, trip.coast, eol);
    printf("Earth twin  %7.3f yr %.*s%s", ages.earth, earth > 60 ? 60 : earth, bar,
           earth > 60 ? ">" : "");
    printf("%s", eol);
    printf("traveller   %7.3f yr %.*s%s", ages.traveller, away > 60 ? 60 : away, bar,
           away > 60 ? ">" : "");
    printf("%s", eol);
    printf("the traveller comes home %.3f yr younger (back at x = %.1e ly, v = %.1e)%s",
           ages.earth - ages.traveller, ages.x, ages.v, eol);
}

/* The twin paradox with a turnaround (handbook S38): set the cruise speed and the coast and
 * read both ages at the reunion. Without a terminal it prints 0.9 c with 1 yr coasts once. */
static int twins_view(void)
{
    if (!isatty(STDIN_FILENO)) {
        twins_frame((TwinTrip){ONE_G, 0.9, 1.0}, "\n");
        return 0;
    }
    tcgetattr(STDIN_FILENO, &saved);
    struct termios raw = saved;
    raw.c_lflag &= ~((tcflag_t)ICANON | (tcflag_t)ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    if (atexit(restore)) {
        restore();
        return 1;
    }
    (void)fputs("\033[2J\033[?25l", stdout);
    int speed = 18, coast = 1; /* cruise in twentieths of c (max 0.99 c), coast in years */
    struct timespec tick = {0, 50 * 1000000L};
    for (;;) {
        char c;
        while (read(STDIN_FILENO, &c, 1) == 1) {
            if (c == 'q') {
                return 0;
            }
            if (c == 'w' && speed < 20) {
                speed++;
            }
            if (c == 's' && speed > 1) {
                speed--;
            }
            if (c == 'c' && coast < 10) {
                coast++;
            }
            if (c == 'x' && coast > 0) {
                coast--;
            }
        }
        double cruise = speed == 20 ? 0.99 : speed / 20.0;
        (void)fputs("\033[H", stdout);
        twins_frame((TwinTrip){ONE_G, cruise, coast}, "\033[K\n");
        puts("w / s cruise speed   c / x longer / shorter coast   q quit\033[K");
        (void)fflush(stdout);
        nanosleep(&tick, NULL);
    }
}

/* One reading of the Thomas view: the spin's direction after 1 to 8 revolutions as compass
 * arrows, and the angle per revolution against -2 pi (gamma - 1). */
static void thomas_frame(double speed, const char *eol)
{
    static const char *const arrows[] = {"->", "/^", "^ ", "^\\", "<-", "v/", "v ", "\\v"};
    double gamma = 1.0 / sqrt(1.0 - speed * speed);
    printf("speed %.2f c  gamma %.4f%s", speed, gamma, eol);
    for (int turns = 1; turns <= 8; turns++) {
        ThomasSpin s = thomas_spin((ThomasOrbit){speed, 1.0, 2000}, turns);
        if (!s.ok) {
            return;
        }
        int dir = (int)lround(s.angle / (3.14159265358979323846 / 4.0));
        dir = ((dir % 8) + 8) % 8;
        printf("after %d turn%s  spin at %8.3f deg  %s%s", turns, turns > 1 ? "s" : " ",
               s.angle * 180.0 / 3.14159265358979323846, arrows[dir], eol);
    }
    printf("one turn: %.6f rad   -2 pi (gamma - 1) = %.6f rad (taken into -pi .. pi)%s",
           thomas_spin((ThomasOrbit){speed, 1.0, 2000}, 1).angle,
           remainder(-2.0 * 3.14159265358979323846 * (gamma - 1.0), 2.0 * 3.14159265358979323846),
           eol);
}

/* Thomas precession (handbook S39): change the orbital speed and watch a torque-free gyroscope
 * come back turned. Without a terminal it prints 0.5 c once. */
static int thomas_view(void)
{
    if (!isatty(STDIN_FILENO)) {
        thomas_frame(0.5, "\n");
        return 0;
    }
    tcgetattr(STDIN_FILENO, &saved);
    struct termios raw = saved;
    raw.c_lflag &= ~((tcflag_t)ICANON | (tcflag_t)ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    if (atexit(restore)) {
        restore();
        return 1;
    }
    (void)fputs("\033[2J\033[?25l", stdout);
    int speed = 10; /* twentieths of c */
    struct timespec tick = {0, 100 * 1000000L};
    for (;;) {
        char c;
        while (read(STDIN_FILENO, &c, 1) == 1) {
            if (c == 'q') {
                return 0;
            }
            if (c == 'w' && speed < 19) {
                speed++;
            }
            if (c == 's' && speed > 1) {
                speed--;
            }
        }
        (void)fputs("\033[H", stdout);
        thomas_frame(speed / 20.0, "\033[K\n");
        puts("w / s faster / slower orbit   q quit\033[K");
        (void)fflush(stdout);
        nanosleep(&tick, NULL);
    }
}

/* S40: the same isolated collision before and after impact, seen in a boosted frame. */
static void collision_frame(double speed, double boost, const char *eol, int smashed)
{
    Collision c = collision_pair(8.0, speed, 8.0, -speed, boost);
    if (!c.ok) {
        return;
    }
    printf("Inelastic collision: two masses of 8, input velocities +/- %.2f c%s", speed, eol);
    printf("Observer boost %+.2f c (relative to the input frame)%s", boost, eol);
    printf("Incoming 1: E %12.8f  p %+12.8f%s", c.energy[0], c.momentum[0], eol);
    printf("Incoming 2: E %12.8f  p %+12.8f%s", c.energy[1], c.momentum[1], eol);
    printf("Total:      E %12.8f  p %+12.8f%s", c.total_energy, c.total_momentum, eol);
    printf("System M = sqrt(E^2 - p^2) = %.12f (before AND after)%s", c.mass, eol);
    printf("%s%s",
           smashed ? "After impact: one composite; all energy retained."
                   : "Before impact: two particles; press Space to smash.",
           eol);
    printf("%sMass %.8f  velocity %+.8f c  internal energy above 16: %.8f%s",
           smashed ? "Outgoing: " : "Predicted outgoing: ", c.mass, c.velocity, c.mass - 16.0, eol);
}

static int collision_view(void)
{
    if (!isatty(STDIN_FILENO)) {
        collision_frame(0.6, 0.0, "\n", 0);
        collision_frame(0.6, 0.6, "\n", 1);
        return 0;
    }
    tcgetattr(STDIN_FILENO, &saved);
    struct termios raw = saved;
    raw.c_lflag &= ~((tcflag_t)ICANON | (tcflag_t)ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    if (atexit(restore)) {
        restore();
        return 1;
    }
    (void)fputs("\033[2J\033[?25l", stdout);
    int speed = 12, boost = 0, smashed = 0; /* twentieths of c, bounded away from light speed */
    struct timespec tick = {0, 100 * 1000000L};
    for (;;) {
        char key;
        while (read(STDIN_FILENO, &key, 1) == 1) {
            if (key == 'q') {
                return 0;
            }
            if (key == 'w' && speed < 19) {
                speed++;
            }
            if (key == 's' && speed > 1) {
                speed--;
            }
            if (key == 'd' && boost < 19) {
                boost++;
            }
            if (key == 'a' && boost > -19) {
                boost--;
            }
            if (key == ' ') {
                smashed = 1;
            }
            if (key == 'r') {
                smashed = 0;
            }
        }
        (void)fputs("\033[H", stdout);
        collision_frame(speed / 20.0, boost / 20.0, "\033[K\n", smashed);
        puts("w/s incoming speed   a/d observer boost   Space smash   r reset   q quit\033[K");
        (void)fflush(stdout);
        nanosleep(&tick, NULL);
    }
}

/* Keys one by one and an empty screen until the program ends. Returns 0, or -1. */
static int raw_screen(void)
{
    tcgetattr(STDIN_FILENO, &saved);
    struct termios raw = saved;
    raw.c_lflag &= ~((tcflag_t)ICANON | (tcflag_t)ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    if (atexit(restore)) {
        restore();
        return -1;
    }
    (void)fputs("\033[2J\033[?25l", stdout);
    return 0;
}

static void end_frame(void)
{
    struct timespec tick = {0, 100 * 1000000L};
    (void)fflush(stdout);
    nanosleep(&tick, NULL);
}

#define BELL_COLS 78

/* The pair flown for `ticks` twentieths; the string stands the strain `percent` / 100. */
typedef struct {
    int ticks, percent, rigid;
} BellView;

static void bell_frame(BellView view, const char *eol)
{
    const BellPair pair = {1.0, 0.5, 400};
    BellShip rear = {1.0, 0.0, 0.0, 0.0};
    BellShip front = {view.rigid ? bell_rigid(&pair) : 1.0, 0.0, 0.5, 0.0};
    for (int k = 0; k < 5 * view.ticks; k++) {
        bell_fly(&rear, 0.01);
        bell_fly(&front, 0.01);
    }
    double gap = front.x - rear.x, apart = bell_distance((const BellShip[]){rear, front});
    double stretched = view.rigid ? apart : bell_string(&pair, rear.t);
    int broken = stretched > 0.5 * (1.0 + view.percent / 100.0);
    /* Forty columns to a unit of length, the rear ship at the third column. */
    char line[BELL_COLS + 1];
    memset(line, ' ', BELL_COLS);
    line[BELL_COLS] = '\0';
    int nose = 3 + (int)lround(40.0 * gap);
    for (int c = 4; c < nose; c++) {
        int torn = broken && c > nose / 2 - 2 && c < nose / 2 + 4;
        line[c] = torn ? ' ' : '-';
    }
    line[2] = '=';
    line[3] = '>';
    line[nose] = '=';
    line[nose + 1] = '>';
    printf("in the launch frame, moving along with the pair%s%s%s", eol, line, eol);
    printf("t %.2f   speed %.4f c   gamma %.4f   distance %.4f%s", rear.t,
           rear.celerity / sqrt(1.0 + rear.celerity * rear.celerity),
           sqrt(1.0 + rear.celerity * rear.celerity), gap, eol);
    printf("distance in the frame of the rear ship %.4f%s", apart, eol);
    printf("string at rest %.4f, strain %.1f %%, it stands %d %%: %s%s", stretched,
           fabs(100.0 * (stretched / 0.5 - 1.0)), view.percent, broken ? "SNAPPED" : "holds", eol);
    printf("front engine: %s%s", view.rigid ? "2/3 of the rear one, rigid pair" : "the same", eol);
}

/* Bell's spaceships (handbook S41). Without a terminal it prints the pair before and after the
 * break and the rigid pair. */
static int bell_view(void)
{
    if (!isatty(STDIN_FILENO)) {
        bell_frame((BellView){10, 20, 0}, "\n");
        bell_frame((BellView){30, 20, 0}, "\n");
        bell_frame((BellView){30, 20, 1}, "\n");
        return 0;
    }
    if (raw_screen() != 0) {
        return 1;
    }
    BellView view = {0, 20, 0};
    for (;;) {
        char key;
        while (read(STDIN_FILENO, &key, 1) == 1) {
            if (key == 'q') {
                return 0;
            }
            if (key == 'w' && view.percent < 200) {
                view.percent += 5;
            }
            if (key == 's' && view.percent > 5) {
                view.percent -= 5;
            }
            if (key == 'e') {
                view.rigid = !view.rigid;
                view.ticks = 0;
            }
            if (key == ' ') {
                view.ticks = 0;
            }
        }
        (void)fputs("\033[H", stdout);
        bell_frame(view, "\033[K\n");
        puts("w/s stronger / weaker string   e weaker front engine   Space start again   q "
             "quit\033[K");
        end_frame();
        if (view.ticks < 80) {
            view.ticks++;
        }
    }
}

#define LIGHT_COLS 78
#define LIGHT_ROWS 21
#define LIGHT_POINTS 4000

/* A star of radius 10 and a ray aimed at `aim`; mass in tenths. A column is one unit wide, a row
 * two high. */
typedef struct {
    int tenths, aim;
} LightView;

static void light_frame(LightView view, const char *eol)
{
    int aim = view.aim, middle = LIGHT_ROWS / 2;
    static StarlightPoint points[LIGHT_POINTS];
    char rows[LIGHT_ROWS][LIGHT_COLS + 1];
    double mass = 0.1 * view.tenths, bend = 0.0;
    for (int r = 0; r < LIGHT_ROWS; r++) {
        double y = 2.0 * (middle - r);
        for (int c = 0; c < LIGHT_COLS; c++) {
            double x = c - 0.5 * LIGHT_COLS + 0.5;
            char empty = r == middle - aim / 2 ? '.' : ' ';
            rows[r][c] = hypot(x, y) <= 10.0 ? '#' : empty;
        }
        rows[r][LIGHT_COLS] = '\0';
    }
    const StarlightBeam beam = {mass, aim, 1000.0 * aim, 0.5};
    int used = starlight_ray(&beam, points, LIGHT_POINTS, &bend);
    int hit = 0;
    for (int k = 0; k < used && !hit; k++) {
        int c = (int)floor(points[k].x + 0.5 * LIGHT_COLS);
        int r = middle - (int)lround(0.5 * points[k].y);
        hit = hypot(points[k].x, points[k].y) < 10.0;
        if (!hit && c >= 0 && c < LIGHT_COLS && r >= 0 && r < LIGHT_ROWS) {
            rows[r][c] = '*';
        }
    }
    for (int r = 0; r < LIGHT_ROWS; r++) {
        printf("%s%s", rows[r], eol);
    }
    const StarlightClimb climb = {mass, 10.0, 1e6, 2000};
    printf("star: radius 10, M = %.1f   ray aimed at b = %d%s", mass, aim, eol);
    if (hit) {
        printf("the ray hits the star%s", eol);
    } else {
        printf("bent by %.3f degrees   4M/b = %.3f degrees%s",
               bend * 180.0 / 3.14159265358979323846,
               4.0 * mass / aim * 180.0 / 3.14159265358979323846, eol);
    }
    printf("light from its surface arrives reddened by z = %.4f   GM/(rc^2) = %.4f%s",
           starlight_redshift(&climb), starlight_weak(&climb), eol);
}

/* A ray past a heavy star (handbook S42 and S24). Without a terminal it prints a light and a heavy
 * star. */
static int light_view(void)
{
    if (!isatty(STDIN_FILENO)) {
        light_frame((LightView){1, 14}, "\n");
        light_frame((LightView){12, 14}, "\n");
        return 0;
    }
    if (raw_screen() != 0) {
        return 1;
    }
    int tenths = 8, aim = 14;
    for (;;) {
        char key;
        while (read(STDIN_FILENO, &key, 1) == 1) {
            if (key == 'q') {
                return 0;
            }
            if (key == 'w' && tenths < 30) {
                tenths++;
            }
            if (key == 's' && tenths > 0) {
                tenths--;
            }
            if (key == 'd' && aim < 20) {
                aim += 2;
            }
            if (key == 'a' && aim > 10) {
                aim -= 2;
            }
        }
        (void)fputs("\033[H", stdout);
        light_frame((LightView){tenths, aim}, "\033[K\n");
        puts("w/s heavier / lighter star   d/a aim farther out / closer   q quit\033[K");
        end_frame();
    }
}

int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "--headless") == 0) {
        return headless(argc > 2 ? argv[2] : ".");
    }
    if (argc > 1 && strcmp(argv[1], "--snapshot") == 0) {
        return snapshot();
    }
    if (argc > 1 && strcmp(argv[1], "--sky") == 0) {
        return sky_svg(argc > 2 ? argv[2] : ".");
    }
    if (argc > 1 && strcmp(argv[1], "--orbit") == 0) {
        return orbit_svg(argc > 2 ? argv[2] : ".");
    }
    if (argc > 1 && strcmp(argv[1], "--thomas") == 0) {
        return thomas_view();
    }
    if (argc > 1 && strcmp(argv[1], "--collisions") == 0) {
        return collision_view();
    }
    if (argc > 1 && strcmp(argv[1], "--bell") == 0) {
        return bell_view();
    }
    if (argc > 1 && strcmp(argv[1], "--starlight") == 0) {
        return light_view();
    }
    if (argc > 1 && strcmp(argv[1], "--twins") == 0) {
        return twins_view();
    }
    if (argc > 1 && strcmp(argv[1], "--gif") == 0) {
        return gif_demo(argc > 2 ? argv[2] : "demo.gif");
    }
    return play();
}
