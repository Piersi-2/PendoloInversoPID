/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzlascl.h
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

#ifndef XZLASCL_H
#define XZLASCL_H

/* Include Files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void b_xzlascl(double cfrom, double cto, int m, double A[4], int iA0);

void c_xzlascl(double cfrom, double cto, int m, double A[3], int iA0);

void xzlascl(double cfrom, double cto, double A[16]);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for xzlascl.h
 *
 * [EOF]
 */
