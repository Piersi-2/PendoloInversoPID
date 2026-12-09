/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sqrt.c
 *
 * Code generation for function 'sqrt'
 *
 */

/* Include files */
#include "sqrt.h"
#include <math.h>

/* Function Definitions */
void b_sqrt(creal_T *x)
{
  double xi;
  double xr;
  double yi;
  double yr;
  xr = x->re;
  xi = x->im;
  if (xi == 0.0) {
    if (xr < 0.0) {
      yr = 0.0;
      yi = sqrt(-xr);
    } else {
      yr = sqrt(xr);
      yi = 0.0;
    }
  } else if (xr == 0.0) {
    if (xi < 0.0) {
      yr = sqrt(-xi / 2.0);
      yi = -yr;
    } else {
      yr = sqrt(xi / 2.0);
      yi = yr;
    }
  } else {
    double absxr;
    absxr = fabs(xr);
    yi = fabs(xi);
    if ((absxr > 4.4942328371557893E+307) || (yi > 4.4942328371557893E+307)) {
      absxr *= 0.5;
      yi *= 0.5;
      if (absxr < yi) {
        yr = absxr / yi;
        yi *= sqrt(yr * yr + 1.0);
      } else if (absxr > yi) {
        yi /= absxr;
        yi = absxr * sqrt(yi * yi + 1.0);
      } else {
        yi = absxr * 1.4142135623730951;
      }
      if (yi > absxr) {
        yr = sqrt(yi) * sqrt(absxr / yi + 1.0);
      } else {
        yr = sqrt(yi) * 1.4142135623730951;
      }
    } else {
      if (absxr < yi) {
        yr = absxr / yi;
        yi *= sqrt(yr * yr + 1.0);
      } else if (absxr > yi) {
        yi /= absxr;
        yi = absxr * sqrt(yi * yi + 1.0);
      } else {
        yi = absxr * 1.4142135623730951;
      }
      yr = sqrt((yi + absxr) * 0.5);
    }
    if (xr > 0.0) {
      yi = 0.5 * (xi / yr);
    } else {
      if (xi < 0.0) {
        yi = -yr;
      } else {
        yi = yr;
      }
      yr = 0.5 * (xi / yi);
    }
  }
  x->re = yr;
  x->im = yi;
}

/* End of code generation (sqrt.c) */
