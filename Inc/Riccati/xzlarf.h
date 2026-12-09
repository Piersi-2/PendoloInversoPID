/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzlarf.h
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

#ifndef XZLARF_H
#define XZLARF_H

/* Include Files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void b_xzlarf(int m, int n, int iv0, double tau, double C_data[], int ic0,
              int ldc, double work_data[]);

void xzlarf(int m, int n, int iv0, double tau, double C[16], int ic0,
            double work[4]);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for xzlarf.h
 *
 * [EOF]
 */
