/*
 * nmpc.h
 *
 * Nonlinear MPC del pendolo. Equivalente C del blocco Simulink
 * "NLMCP/Nonlinear MPC Controller" con l'oggetto nlobj di AnalisiCosto.m.
 *
 * Ad ogni campione minimizza, rispetto alle NMPC_NC mosse libere, il costo
 * standard di nlmpc con riferimento nullo:
 *
 *   J = sum_{i=1..NP}    q1*dtheta(k+i)^2 + q2*theta(k+i)^2
 *     + sum_{i=0..NP-1}  r*u(k+i)^2 + rd*(u(k+i) - u(k+i-1))^2
 *
 * dove u(k-1) e' il comando del campione precedente e, oltre le prime
 * NMPC_NC mosse, u resta costante.
 *
 * Convenzioni:
 *  - stato    x = [dtheta; theta]   [rad/s; rad]  (come xPend nel main)
 *  - comando  u = ddx               [m/s^2]       (come l'uscita mv del blocco)
 *  - nmpc_step va chiamata una volta ogni NMPC_TS secondi
 */

#ifndef NMPC_H
#define NMPC_H

#include "nmpc_model.h"

typedef struct NMPC {
    nmpc_real u_seq[NMPC_NC];   /* mosse ottime u(k)...u(k+NC-1); u_seq[0] e' quella applicata */
    nmpc_real u_prev;           /* comando del campione precedente (last_mv)                  */
    nmpc_real cost;             /* J della soluzione trovata                                  */
    int       iterations;       /* iterazioni del solver nell'ultimo campione                 */
} NMPC;

void   nmpc_init(NMPC *mpc);
double nmpc_step(NMPC *mpc, const double x[NMPC_NX]);

#endif /* NMPC_H */
