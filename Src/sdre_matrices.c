/*
 * sdre_matrices.c
 *
 * Parametrizzazione SDC del pendolo, traduzione 1:1 del blocco
 * Simulink "Pendolo/Matrici Sdre":
 *
 *   A = [ -k/(J_p+m*L^2)   m*g*L*sinc(theta)/(J_p+m*L^2) ;
 *          1                0                            ]
 *   B = [  m*L*cos(theta)/(J_p+m*L^2) ;
 *          0                          ]
 *
 * con sinc(theta) = sin(theta)/theta, e limite sinc -> 1 per theta -> 0
 * (soglia identica al modello Simulink: 1e-4 rad).
 */

#include <math.h>
#include "sdre_matrices.h"

/* Parametri fisici del pendolo*/
#define SDRE_M    0.062
#define SDRE_L    0.303
#define SDRE_JP   0.0019874
#define SDRE_G    9.8065
#define SDRE_TOL  1.0e-4
#define SDRE_K    0.002


void sdre_matrices(double theta, double A[4], double B[2])
{
	double sint;
	    if (fabs(theta) < SDRE_TOL) {
	        sint = 1.0;
	    } else {
	        sint = sin(theta) / theta;
	    }
    const double D = SDRE_JP + SDRE_M * SDRE_L * SDRE_L; /* J_p + m*L^2 */

    A[0] = -SDRE_K / D;                          /* a11 */
    A[1] = 1.0;                                  /* a21 */
    A[2] = SDRE_M * SDRE_G * SDRE_L * sint / D;  /* a12 */
    A[3] = 0.0;                                  /* a22 */

    B[0] = SDRE_M * SDRE_L * cos(theta) / D;     /* b11 */
    B[1] = 0.0;                                  /* b21 */
}
