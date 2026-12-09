/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: closed_form2_K.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 11:17:45
 */

/* Include Files */
#include "closed_form2_K.h"
#include "closed_form2_K_rtwutil.h"
#include "power.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : double R
 *                const double Q[4]
 *                const double B[2]
 *                const double A[4]
 *                double K[2]
 * Return Type  : void
 */
void closed_form2_K(double R, const double Q[4], const double B[2],
                    const double A[4], double K[2])
{
  creal_T SR1;
  creal_T c20;
  double b_c;
  double b_c14_tmp;
  double c;
  double c13;
  double c13_tmp;
  double c14;
  double c14_tmp;
  double c15;
  double c17;
  double c17_tmp;
  double c18;
  double c19;
  double c24;
  double c_c;
  double c_c14_tmp;
  double d_c;
  double d_c14_tmp;
  double e_c14_tmp;
  double f_c14_tmp;
  double g_c14_tmp;
  double p211;
  c13_tmp = B[0] * B[0];
  c19 = 4.0 * A[0] * A[2] * R;
  c13 = c19 / (A[1] * c13_tmp);
  c = rt_powd_snf(A[2], 3.0);
  b_c = rt_powd_snf(B[0], 4.0);
  c14_tmp = A[0] * A[0];
  b_c14_tmp = R * R;
  c_c14_tmp = A[2] * A[2];
  c24 = 2.0 * c * A[1] * b_c14_tmp;
  d_c14_tmp = c_c14_tmp * c13_tmp * Q[0] * R;
  c15 = 2.0 * A[2] * A[1] * c13_tmp * Q[3] * R;
  e_c14_tmp = b_c * Q[0] * Q[3];
  p211 = 2.0 * c14_tmp;
  f_c14_tmp = p211 * c_c14_tmp;
  g_c14_tmp = A[1] * A[1];
  c14 = 2.0 *
        (((((f_c14_tmp * b_c14_tmp - c14_tmp * c13_tmp * Q[3] * R) - c24) -
           d_c14_tmp) -
          c15) -
         e_c14_tmp) /
        (g_c14_tmp * b_c);
  c_c = rt_powd_snf(B[0], 6.0);
  c15 = c19 *
        ((((-c14_tmp * c13_tmp * Q[3] * R - c24) - d_c14_tmp) - c15) -
         e_c14_tmp) /
        (rt_powd_snf(A[1], 3.0) * c_c);
  e_c14_tmp = rt_powd_snf(R, 3.0);
  d_c = rt_powd_snf(A[2], 4.0);
  c17_tmp = c13 * c13;
  c17 = c14 - 0.375 * c17_tmp;
  c18 = (c15 - 0.5 * c13 * c14) + 0.125 * rt_powd_snf(c13, 3.0);
  c19 = 4.0 * c14_tmp;
  c24 = Q[3] * Q[3];
  d_c14_tmp = Q[0] * Q[0];
  c19 = (((((((((((((((rt_powd_snf(A[0], 4.0) * c13_tmp * c24 * b_c14_tmp +
                       c19 * c * A[1] * Q[3] * e_c14_tmp) +
                      f_c14_tmp * c13_tmp * Q[0] * Q[3] * b_c14_tmp) +
                     c19 * A[2] * A[1] * c13_tmp * c24 * b_c14_tmp) +
                    p211 * b_c * Q[0] * c24 * R) +
                   4.0 * rt_powd_snf(A[2], 5.0) * A[1] * Q[0] * e_c14_tmp) -
                  4.0 * d_c * g_c14_tmp * Q[3] * e_c14_tmp) +
                 d_c * c13_tmp * d_c14_tmp * b_c14_tmp) +
                8.0 * c * A[1] * c13_tmp * Q[0] * Q[3] * b_c14_tmp) -
               8.0 * c_c14_tmp * g_c14_tmp * c13_tmp * c24 * b_c14_tmp) +
              2.0 * c_c14_tmp * b_c * d_c14_tmp * Q[3] * R) +
             4.0 * A[2] * A[1] * b_c * Q[0] * c24 * R) -
            4.0 * g_c14_tmp * b_c * rt_powd_snf(Q[3], 3.0) * R) +
           c_c * d_c14_tmp * c24) /
              (rt_powd_snf(A[1], 4.0) * c_c) -
          0.25 * c13 * c15) +
         0.0625 * c17_tmp * c14) -
        0.01171875 * rt_powd_snf(c13, 4.0);
  c24 = (rt_powd_snf(c17, 3.0) + 13.5 * (c18 * c18)) - 36.0 * c19 * c17;
  c14_tmp = c17 * c17 + 12.0 * c19;
  c20.re = c24 * c24 - rt_powd_snf(c14_tmp, 3.0);
  c20.im = 0.0;
  b_sqrt(&c20);
  c20.re += c24;
  c20 = power(c20);
  /*  --- ramo p21: P1 e P2 usano ENTRAMBE p211 (+c3) --- */
  p211 = (A[2] * R + sqrt(R) * sqrt(c_c14_tmp * R + c13_tmp * Q[3])) / c13_tmp;
  /*  per P2: identico, p211 resta (a12*r11 + c3)/b11^2   <-- NON cambia */
  if (c20.im == 0.0) {
    b_c = c20.re / 3.0;
    b_c14_tmp = 0.0;
  } else if (c20.re == 0.0) {
    b_c = 0.0;
    b_c14_tmp = c20.im / 3.0;
  } else {
    b_c = c20.re / 3.0;
    b_c14_tmp = c20.im / 3.0;
  }
  d_c = 3.0 * c20.re;
  c17_tmp = 3.0 * c20.im;
  if (c17_tmp == 0.0) {
    e_c14_tmp = c14_tmp / d_c;
    c19 = 0.0;
  } else if (d_c == 0.0) {
    if (c14_tmp == 0.0) {
      e_c14_tmp = 0.0 / c17_tmp;
      c19 = 0.0;
    } else {
      e_c14_tmp = 0.0;
      c19 = -(c14_tmp / c17_tmp);
    }
  } else {
    d_c14_tmp = fabs(d_c);
    c19 = fabs(c17_tmp);
    if (d_c14_tmp > c19) {
      c19 = c17_tmp / d_c;
      c15 = d_c + c19 * c17_tmp;
      e_c14_tmp = (c14_tmp + c19 * 0.0) / c15;
      c19 = (0.0 - c19 * c14_tmp) / c15;
    } else if (c19 == d_c14_tmp) {
      if (d_c > 0.0) {
        c19 = 0.5;
      } else {
        c19 = -0.5;
      }
      e_c14_tmp = c14_tmp * c19 / d_c14_tmp;
      if (c17_tmp > 0.0) {
        c24 = 0.5;
      } else {
        c24 = -0.5;
      }
      c19 = (0.0 * c19 - c14_tmp * c24) / d_c14_tmp;
    } else {
      c19 = d_c / c17_tmp;
      c15 = c17_tmp + c19 * d_c;
      e_c14_tmp = c19 * c14_tmp / c15;
      c19 = (c19 * 0.0 - c14_tmp) / c15;
    }
  }
  SR1.re = (-(2.0 * c17) / 3.0 + b_c) + e_c14_tmp;
  SR1.im = b_c14_tmp + c19;
  b_sqrt(&SR1);
  /*  --- ramo p22: P1 usa p221 = ++ --- */
  if (c17_tmp == 0.0) {
    c = c14_tmp / d_c;
    c17_tmp = 0.0;
  } else if (d_c == 0.0) {
    if (c14_tmp == 0.0) {
      c = 0.0 / c17_tmp;
      c17_tmp = 0.0;
    } else {
      c = 0.0;
      c17_tmp = -(c14_tmp / c17_tmp);
    }
  } else {
    c24 = fabs(d_c);
    c19 = fabs(c17_tmp);
    if (c24 > c19) {
      c15 = c17_tmp / d_c;
      c19 = d_c + c15 * c17_tmp;
      c = (c14_tmp + c15 * 0.0) / c19;
      c17_tmp = (0.0 - c15 * c14_tmp) / c19;
    } else if (c19 == c24) {
      if (d_c > 0.0) {
        c15 = 0.5;
      } else {
        c15 = -0.5;
      }
      c = c14_tmp * c15 / c24;
      if (c17_tmp > 0.0) {
        c19 = 0.5;
      } else {
        c19 = -0.5;
      }
      c17_tmp = (0.0 * c15 - c14_tmp * c19) / c24;
    } else {
      c15 = d_c / c17_tmp;
      c19 = c17_tmp + c15 * d_c;
      c = c15 * c14_tmp / c19;
      c17_tmp = (c15 * 0.0 - c14_tmp) / c19;
    }
  }
  d_c = 8.0 * c18;
  c15 = 4.0 * SR1.re;
  d_c14_tmp = 4.0 * SR1.im;
  if (d_c14_tmp == 0.0) {
    c15 = d_c / c15;
    d_c14_tmp = 0.0;
  } else if (c15 == 0.0) {
    if (d_c == 0.0) {
      c15 = 0.0 / d_c14_tmp;
      d_c14_tmp = 0.0;
    } else {
      c15 = 0.0;
      d_c14_tmp = -(d_c / d_c14_tmp);
    }
  } else {
    e_c14_tmp = fabs(c15);
    c19 = fabs(d_c14_tmp);
    if (e_c14_tmp > c19) {
      c24 = d_c14_tmp / c15;
      c19 = c15 + c24 * d_c14_tmp;
      c15 = (d_c + c24 * 0.0) / c19;
      d_c14_tmp = (0.0 - c24 * d_c) / c19;
    } else if (c19 == e_c14_tmp) {
      if (c15 > 0.0) {
        c24 = 0.5;
      } else {
        c24 = -0.5;
      }
      c15 = d_c * c24 / e_c14_tmp;
      if (d_c14_tmp > 0.0) {
        c19 = 0.5;
      } else {
        c19 = -0.5;
      }
      d_c14_tmp = (0.0 * c24 - d_c * c19) / e_c14_tmp;
    } else {
      c24 = c15 / d_c14_tmp;
      c19 = d_c14_tmp + c24 * c15;
      c15 = c24 * d_c / c19;
      d_c14_tmp = (c24 * 0.0 - d_c) / c19;
    }
  }
  c20.re = ((-(4.0 * c17) / 3.0 - b_c) - c) - c15;
  c20.im = ((0.0 - b_c14_tmp) - c17_tmp) - d_c14_tmp;
  b_sqrt(&c20);
  c20.re = (-c13 / 4.0 + 0.5 * SR1.re) - 0.5 * c20.re;
  c20.im = 0.5 * SR1.im - 0.5 * c20.im;
  /*  --- p11: NB SEGNO MENO. P1 usa p211 e p221 --- */
  /*  --- matrice P1 = [p1111 p211; p211 p221] --- */
  c15 = -(1.0 / R);
  c24 = -(A[0] * p211 + A[1] * c20.re);
  c19 = A[2] - c13_tmp * p211 / R;
  if (-(A[1] * c20.im) == 0.0) {
    c24 /= c19;
  } else if (c24 == 0.0) {
    c24 = 0.0;
  } else {
    c24 /= c19;
  }
  memset(&K[0], 0, sizeof(double) << 1);
  d_c14_tmp = c15 * B[0];
  c19 = c15 * B[1];
  K[0] = (K[0] + d_c14_tmp * c24) + c19 * p211;
  K[1] = (K[1] + d_c14_tmp * p211) + c19 * c20.re;
}

/*
 * File trailer for closed_form2_K.c
 *
 * [EOF]
 */
