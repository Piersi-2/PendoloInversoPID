/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * power.c
 *
 * Code generation for function 'power'
 *
 */

/* Include files */
#include "power.h"
#include <math.h>

/* Function Definitions */
creal_T power(const creal_T a)
{
  creal_T y;
  double r;
  if ((a.im == 0.0) && (a.re >= 0.0)) {
    y.re = pow(a.re, 0.33333333333333331);
    y.im = 0.0;
  } else {
    double b_im;
    if (a.im == 0.0) {
      if (a.re < 0.0) {
        r = log(fabs(a.re));
        b_im = 3.1415926535897931;
      } else {
        r = log(a.re);
        b_im = 0.0;
      }
    } else {
      bool guard1;
      b_im = fabs(a.re);
      guard1 = false;
      if (b_im > 8.9884656743115785E+307) {
        guard1 = true;
      } else {
        double b;
        b = fabs(a.im);
        if (b > 8.9884656743115785E+307) {
          guard1 = true;
        } else {
          if (b_im < b) {
            r = b_im / b;
            r = b * sqrt(r * r + 1.0);
          } else if (b_im > b) {
            r = b / b_im;
            r = b_im * sqrt(r * r + 1.0);
          } else {
            r = b_im * 1.4142135623730951;
          }
          r = log(r);
          b_im = atan2(a.im, a.re);
        }
      }
      if (guard1) {
        r = fabs(a.re / 2.0);
        b_im = fabs(a.im / 2.0);
        if (r < b_im) {
          r /= b_im;
          r = b_im * sqrt(r * r + 1.0);
        } else if (r > b_im) {
          b_im /= r;
          r *= sqrt(b_im * b_im + 1.0);
        } else {
          r *= 1.4142135623730951;
        }
        r = log(r) + 0.69314718055994529;
        b_im = atan2(a.im, a.re);
      }
    }
    r *= 0.33333333333333331;
    b_im *= 0.33333333333333331;
    if (r == 0.0) {
      y.re = cos(b_im);
      y.im = sin(b_im);
    } else if (b_im == 0.0) {
      y.re = exp(r);
      y.im = 0.0;
    } else {
      r = exp(r / 2.0);
      y.re = r * (r * cos(b_im));
      y.im = r * (r * sin(b_im));
    }
  }
  return y;
}

/* End of code generation (power.c) */
