/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: qr.h
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

#ifndef QR_H
#define QR_H

/* Include Files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void qr(const double A_data[], const int A_size[2], double Q_data[],
        int Q_size[2], double R_data[], int R_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for qr.h
 *
 * [EOF]
 */
