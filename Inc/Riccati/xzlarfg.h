/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzlarfg.h
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

#ifndef XZLARFG_H
#define XZLARFG_H

/* Include Files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
double b_xzlarfg(int n, double *alpha1, double x[3]);

double c_xzlarfg(int n, double *alpha1, double x_data[], int ix0);

double xzlarfg(int n, double *alpha1, double x[16], int ix0);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for xzlarfg.h
 *
 * [EOF]
 */
