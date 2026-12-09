/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: kron.h
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

#ifndef KRON_H
#define KRON_H

/* Include Files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void kron(const double A_data[], const int A_size[2], const double B_data[],
          const int B_size[2], double K_data[], int K_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for kron.h
 *
 * [EOF]
 */
