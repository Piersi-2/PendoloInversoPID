/*
 * nmpc.c
 */

#include <tgmath.h>
#include "nmpc.h"

#define NX  NMPC_NX
#define NP  NMPC_NP
#define NC  NMPC_NC

static const nmpc_real Q[NX]    = { NMPC_Q_DTHETA, NMPC_Q_THETA };
static const nmpc_real R        = NMPC_R_U;
static const nmpc_real RD       = NMPC_R_DU;
static const nmpc_real STEP_TOL = NMPC_STEP_TOL;
static const nmpc_real COST_TOL = NMPC_COST_TOL;

/* smorzamento di Levenberg-Marquardt */
static const nmpc_real LAMBDA_INIT = 1e-3;
static const nmpc_real LAMBDA_UP   = 10;
static const nmpc_real LAMBDA_DOWN = 0.1;

/* Modello quadratico locale del costo attorno a una sequenza di mosse z.
 * g e H sono gradiente e Hessiana (approssimazione di Gauss-Newton) di J/2. */
typedef struct {
    nmpc_real J;
    nmpc_real g[NC];
    nmpc_real H[NC][NC];
} CostModel;


/* ---- costo sull'orizzonte e sue derivate rispetto alle mosse libere ----
 * Simula il modello a partire dallo stato misurato e propaga insieme la
 * sensibilita' S = dx/dz dello stato predetto rispetto alle mosse. */
static void build_cost_model(const nmpc_real x0[NX], const nmpc_real z[NC],
                             nmpc_real u_prev, CostModel *m)
{
    nmpc_real x[NX], x_next[NX], Fx[NX][NX], Fu[NX];
    nmpc_real S[NX][NC];

    m->J = 0;
    for (int a = 0; a < NC; a++) {
        m->g[a] = 0;
        for (int b = 0; b < NC; b++)
            m->H[a][b] = 0;
    }
    for (int i = 0; i < NX; i++) {
        x[i] = x0[i];
        for (int a = 0; a < NC; a++)
            S[i][a] = 0;
    }

    for (int k = 0; k < NP; k++) {
        const int j = (k < NC) ? k : NC - 1;    /* mossa attiva al passo k */
        const nmpc_real u = z[j];

        /* termine su u */
        m->J       += R * u * u;
        m->g[j]    += R * u;
        m->H[j][j] += R;

        /* termine sulla variazione di u, nullo oltre l'orizzonte di controllo */
        if (k < NC) {
            const nmpc_real du = u - (k == 0 ? u_prev : z[k - 1]);

            m->J       += RD * du * du;
            m->g[k]    += RD * du;
            m->H[k][k] += RD;
            if (k > 0) {
                m->g[k - 1]        -= RD * du;
                m->H[k - 1][k - 1] += RD;
                m->H[k - 1][k]     -= RD;
                m->H[k][k - 1]     -= RD;
            }
        }

        /* predizione di un passo: x <- F(x,u), S <- Fx*S + Fu sulla colonna j */
        nmpc_model_step(x, u, x_next, Fx, Fu);
        for (int a = 0; a < NC; a++) {
            nmpc_real s[NX];
            for (int i = 0; i < NX; i++) {
                s[i] = 0;
                for (int l = 0; l < NX; l++)
                    s[i] += Fx[i][l] * S[l][a];
            }
            for (int i = 0; i < NX; i++)
                S[i][a] = s[i];
        }
        for (int i = 0; i < NX; i++) {
            S[i][j] += Fu[i];
            x[i] = x_next[i];
        }

        /* termine sullo stato predetto */
        for (int i = 0; i < NX; i++) {
            m->J += Q[i] * x[i] * x[i];
            for (int a = 0; a < NC; a++) {
                const nmpc_real qs = Q[i] * S[i][a];

                m->g[a] += qs * x[i];
                for (int b = 0; b < NC; b++)
                    m->H[a][b] += qs * S[i][b];
            }
        }
    }
}


/* ---- passo del solver: (H + lambda*diag(H)) dz = -g, con Cholesky ----
 * Ritorna 0 se la matrice non risulta definita positiva. */
static int solve_step(const CostModel *m, nmpc_real lambda, nmpc_real dz[NC])
{
    nmpc_real chol[NC][NC];

    for (int i = 0; i < NC; i++) {
        for (int j = 0; j <= i; j++) {
            nmpc_real s = m->H[i][j];
            for (int l = 0; l < j; l++)
                s -= chol[i][l] * chol[j][l];

            if (i != j) {
                chol[i][j] = s / chol[j][j];
            } else {
                s += lambda * m->H[i][i];
                if (s <= 0)
                    return 0;
                chol[i][i] = sqrt(s);
            }
        }
    }

    for (int i = 0; i < NC; i++) {          /* chol * y = -g */
        nmpc_real s = -m->g[i];
        for (int l = 0; l < i; l++)
            s -= chol[i][l] * dz[l];
        dz[i] = s / chol[i][i];
    }
    for (int i = NC - 1; i >= 0; i--) {     /* chol' * dz = y */
        nmpc_real s = dz[i];
        for (int l = i + 1; l < NC; l++)
            s -= chol[l][i] * dz[l];
        dz[i] = s / chol[i][i];
    }
    return 1;
}


void nmpc_init(NMPC *mpc)
{
    for (int i = 0; i < NC; i++)
        mpc->u_seq[i] = 0;
    mpc->u_prev     = 0;
    mpc->cost       = 0;
    mpc->iterations = 0;
}


double nmpc_step(NMPC *mpc, const double x_meas[NX])
{
    nmpc_real x0[NX];
    nmpc_real z_trial[NC], dz[NC];
    nmpc_real lambda = LAMBDA_INIT;
    CostModel cur, trial;

    for (int i = 0; i < NX; i++)
        x0[i] = (nmpc_real)x_meas[i];

    /* warm start: soluzione del campione precedente traslata di un passo */
    for (int i = 0; i < NC - 1; i++)
        mpc->u_seq[i] = mpc->u_seq[i + 1];

    /* ---- solver: Gauss-Newton smorzato (Levenberg-Marquardt) ---- */
    build_cost_model(x0, mpc->u_seq, mpc->u_prev, &cur);
    mpc->iterations = 0;

    for (int iter = 0; iter < NMPC_MAX_ITER; iter++) {
        nmpc_real step = 0;

        if (!solve_step(&cur, lambda, dz)) {
            lambda *= LAMBDA_UP;
            continue;
        }
        for (int i = 0; i < NC; i++) {
            z_trial[i] = mpc->u_seq[i] + dz[i];
            if (fabs(dz[i]) > step)
                step = fabs(dz[i]);
        }
        if (step < STEP_TOL)
            break;

        build_cost_model(x0, z_trial, mpc->u_prev, &trial);
        mpc->iterations++;

        /* il passo e' accettato solo se il costo vero non aumenta,
         * a meno della risoluzione numerica con cui J e' calcolato */
        const nmpc_real noise = COST_TOL * cur.J;

        if (trial.J <= cur.J + noise) {
            const nmpc_real decrease = cur.J - trial.J;

            for (int i = 0; i < NC; i++)
                mpc->u_seq[i] = z_trial[i];
            cur = trial;
            lambda *= LAMBDA_DOWN;

            if (decrease < noise)
                break;
        } else {
            lambda *= LAMBDA_UP;
        }
    }

    mpc->cost   = cur.J;
    mpc->u_prev = mpc->u_seq[0];

    return (double)mpc->u_seq[0];
}
