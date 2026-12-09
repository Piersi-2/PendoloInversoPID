/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: eye.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "eye.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : double varargin_1
 *                double I_data[]
 *                int I_size[2]
 * Return Type  : void
 */
void eye(double varargin_1, double I_data[], int I_size[2])
{
  int k;
  int loop_ub;
  I_size[0] = (int)varargin_1;
  I_size[1] = (int)varargin_1;
  loop_ub = (int)varargin_1 * (int)varargin_1;
  if (loop_ub - 1 >= 0) {
    memset(&I_data[0], 0, (unsigned int)loop_ub * sizeof(double));
  }
  loop_ub = (unsigned char)(int)varargin_1;
  for (k = 0; k < loop_ub; k++) {
    I_data[k + (int)varargin_1 * k] = 1.0;
  }
}

/*
 * File trailer for eye.c
 *
 * [EOF]
 */
