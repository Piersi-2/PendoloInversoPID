/*
 * nmpc_config.h
 *
 * Tutti i numeri dell'NMPC: parametri del pendolo, oggetto nlobj
 * di AnalisiCosto.m, opzioni del solver.
 */

#ifndef NMPC_CONFIG_H
#define NMPC_CONFIG_H

/* ---- tipo numerico dei calcoli interni ----
 * 1: float  (FPU hardware del Cortex-M4)
 * 0: double (emulato in software sul Cortex-M4: circa 6 volte piu' lento) */
#define NMPC_USE_FLOAT  1

#if NMPC_USE_FLOAT
typedef float nmpc_real;
#else
typedef double nmpc_real;
#endif

/* ---- pendolo (stessi valori di sdre_matrices.c) ---- */
#define NMPC_PEND_M    0.062
#define NMPC_PEND_L    0.303
#define NMPC_PEND_JP   0.0019874
#define NMPC_PEND_G    9.8065
#define NMPC_PEND_K    0.002

/* ---- nlobj ---- */
#define NMPC_TS   0.01    /* nlobj.Ts                */
#define NMPC_NP   40      /* nlobj.PredictionHorizon */
#define NMPC_NC   5       /* nlobj.ControlHorizon    */

/* nlmpc eleva al quadrato i suoi Weights: questi sono gia' i quadrati,
 * cioe' le Q e R usate anche dall'SDRE */
#define NMPC_Q_DTHETA  10.0     /* Weights.OutputVariables(1)^2                     */
#define NMPC_Q_THETA   100.0    /* Weights.OutputVariables(2)^2                     */
#define NMPC_R_U       1.222    /* Weights.ManipulatedVariables^2                   */
#define NMPC_R_DU      0.01  /*forse è da mettere = 0, così non nullo in toeria sarebbe da considerare sulla funzione di costo    /* Weights.ManipulatedVariablesRate^2 (default 0.1) */

/* ---- solver ---- */
#define NMPC_MAX_ITER     2       /* iterazioni massime per campione                  */
#define NMPC_STEP_TOL     1e-4    /* arresto: correzione massima su u [m/s^2]         */
#define NMPC_COST_TOL     1e-6    /* arresto: variazione relativa di J non misurabile */
#define NMPC_NEWTON_ITER  2       /* iterazioni di Newton del passo trapezoidale      */

#endif /* NMPC_CONFIG_H */
