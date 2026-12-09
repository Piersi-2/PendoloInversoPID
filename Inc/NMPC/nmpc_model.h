/*
 * nmpc_model.h
 *
 * Modello di predizione del pendolo, lo stesso del blocco Simulink:
 *   ddtheta = (-k*dtheta + m*g*L*sin(theta) + m*L*cos(theta)*ddx) / (J_p + m*L^2)
 *
 * Convenzioni:
 *  - stato    x = [dtheta; theta]   [rad/s; rad]
 *  - ingresso u = ddx               [m/s^2]
 *  - discretizzazione: regola trapezoidale implicita con passo NMPC_TS,
 *    la stessa che nlmpc applica a una stateFcn a tempo continuo
 */

#ifndef NMPC_MODEL_H
#define NMPC_MODEL_H

#include "nmpc_config.h"

#define NMPC_NX  2

/* Un passo di predizione: x_next = F(x, u), con Fx = dF/dx e Fu = dF/du. */
void nmpc_model_step(const nmpc_real x[NMPC_NX], nmpc_real u,
                     nmpc_real x_next[NMPC_NX],
                     nmpc_real Fx[NMPC_NX][NMPC_NX],
                     nmpc_real Fu[NMPC_NX]);

#endif /* NMPC_MODEL_H */
