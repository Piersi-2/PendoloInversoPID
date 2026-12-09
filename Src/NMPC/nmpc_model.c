/*
 * nmpc_model.c
 */

#include <tgmath.h>
#include "nmpc_model.h"

/* ddtheta = C_W*dtheta + C_S*sin(theta) + C_C*cos(theta)*u */
#define INERTIA  (NMPC_PEND_JP + NMPC_PEND_M * NMPC_PEND_L * NMPC_PEND_L)

static const nmpc_real C_W = -NMPC_PEND_K / INERTIA;
static const nmpc_real C_S =  NMPC_PEND_M * NMPC_PEND_G * NMPC_PEND_L / INERTIA;
static const nmpc_real C_C =  NMPC_PEND_M * NMPC_PEND_L / INERTIA;

static const nmpc_real TS      = NMPC_TS;
static const nmpc_real HALF_TS = NMPC_TS / 2;


/* ---- dinamica a tempo continuo: f = dx/dt, A = df/dx, B = df/du ---- */
static void dynamics(const nmpc_real x[2], nmpc_real u,
                     nmpc_real f[2], nmpc_real A[2][2], nmpc_real B[2])
{
    const nmpc_real s = sin(x[1]);
    const nmpc_real c = cos(x[1]);

    f[0] = C_W * x[0] + C_S * s + C_C * c * u;
    f[1] = x[0];

    A[0][0] = C_W;
    A[0][1] = C_S * c - C_C * s * u;
    A[1][0] = 1;
    A[1][1] = 0;

    B[0] = C_C * c;
    B[1] = 0;
}

/* Minv = (I - Ts/2 * A)^-1 */
static void implicit_inverse(const nmpc_real A[2][2], nmpc_real Minv[2][2])
{
    const nmpc_real m00 = 1 - HALF_TS * A[0][0];
    const nmpc_real m01 =   - HALF_TS * A[0][1];
    const nmpc_real m10 =   - HALF_TS * A[1][0];
    const nmpc_real m11 = 1 - HALF_TS * A[1][1];
    const nmpc_real det = m00 * m11 - m01 * m10;

    Minv[0][0] =  m11 / det;
    Minv[0][1] = -m01 / det;
    Minv[1][0] = -m10 / det;
    Minv[1][1] =  m00 / det;
}


/* ---- passo trapezoidale implicito ----
 *   x+ = x + Ts/2 * ( f(x,u) + f(x+,u) )
 */
void nmpc_model_step(const nmpc_real x[NMPC_NX], nmpc_real u,
                     nmpc_real x_next[NMPC_NX],
                     nmpc_real Fx[NMPC_NX][NMPC_NX],
                     nmpc_real Fu[NMPC_NX])
{
    nmpc_real f[2],  A[2][2],  B[2];     /* valutati in x  */
    nmpc_real fn[2], An[2][2], Bn[2];    /* valutati in x+ */
    nmpc_real Minv[2][2];

    dynamics(x, u, f, A, B);

    /* punto di partenza: Eulero esplicito */
    x_next[0] = x[0] + TS * f[0];
    x_next[1] = x[1] + TS * f[1];
    dynamics(x_next, u, fn, An, Bn);

    /* Newton sul residuo r(x+) = x+ - x - Ts/2*(f + f+), con dr/dx+ = I - Ts/2*A+ */
    for (int it = 0; it < NMPC_NEWTON_ITER; it++) {
        const nmpc_real r0 = x_next[0] - x[0] - HALF_TS * (f[0] + fn[0]);
        const nmpc_real r1 = x_next[1] - x[1] - HALF_TS * (f[1] + fn[1]);

        implicit_inverse(An, Minv);
        x_next[0] -= Minv[0][0] * r0 + Minv[0][1] * r1;
        x_next[1] -= Minv[1][0] * r0 + Minv[1][1] * r1;
        dynamics(x_next, u, fn, An, Bn);
    }

    /* derivate del passo, dal teorema della funzione implicita:
     *   (I - Ts/2*A+) dx+ = (I + Ts/2*A) dx + Ts/2*(B + B+) du */
    implicit_inverse(An, Minv);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            Fx[i][j] = Minv[i][j];
            for (int l = 0; l < 2; l++)
                Fx[i][j] += HALF_TS * Minv[i][l] * A[l][j];
        }
        Fu[i] = 0;
        for (int l = 0; l < 2; l++)
            Fu[i] += HALF_TS * Minv[i][l] * (B[l] + Bn[l]);
    }
}
