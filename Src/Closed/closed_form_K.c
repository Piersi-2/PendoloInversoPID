/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *  
 * closed_form_K.c
 *
 * Code generation for function 'closed_form_K'
 *
 */

/* Include files */
#include "closed_form_K.h"
#include "power.h"
#include "sqrt.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void closed_form_K(double R, const double Q[4], const double B[2],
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
  double c14_tmp_tmp;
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
  double p211;
  c13_tmp = B[0] * B[0];
  c19 = 4.0 * A[0] * A[2] * R;
  c13 = c19 / (A[1] * c13_tmp);
  c = pow(A[2], 3.0);
  b_c = pow(B[0], 4.0);
  c14_tmp = A[0] * A[0];
  p211 = R * R;
  b_c14_tmp = A[2] * A[2];
  c24 = 2.0 * c * A[1] * p211;
  c_c14_tmp = b_c14_tmp * c13_tmp * Q[0] * R;
  c15 = 2.0 * A[2] * A[1] * c13_tmp * Q[3] * R;
  d_c14_tmp = b_c * Q[0] * Q[3];
  c14_tmp_tmp = 2.0 * c14_tmp;
  e_c14_tmp = c14_tmp_tmp * b_c14_tmp;
  f_c14_tmp = A[1] * A[1];
  c14 = 2.0 *
        (((((e_c14_tmp * p211 - c14_tmp * c13_tmp * Q[3] * R) - c24) -
           c_c14_tmp) -
          c15) -
         d_c14_tmp) /
        (f_c14_tmp * b_c);
  c_c = pow(B[0], 6.0);
  c15 = c19 *
        ((((-c14_tmp * c13_tmp * Q[3] * R - c24) - c_c14_tmp) - c15) -
         d_c14_tmp) /
        (pow(A[1], 3.0) * c_c);
  d_c14_tmp = pow(R, 3.0);
  d_c = pow(A[2], 4.0);
  c17_tmp = c13 * c13;
  c17 = c14 - 0.375 * c17_tmp;
  c18 = (c15 - 0.5 * c13 * c14) + 0.125 * pow(c13, 3.0);
  c19 = 4.0 * c14_tmp;
  c24 = Q[3] * Q[3];
  c_c14_tmp = Q[0] * Q[0];
  c19 = (((((((((((((((pow(A[0], 4.0) * c13_tmp * c24 * p211 +
                       c19 * c * A[1] * Q[3] * d_c14_tmp) +
                      e_c14_tmp * c13_tmp * Q[0] * Q[3] * p211) +
                     c19 * A[2] * A[1] * c13_tmp * c24 * p211) +
                    c14_tmp_tmp * b_c * Q[0] * c24 * R) +
                   4.0 * pow(A[2], 5.0) * A[1] * Q[0] * d_c14_tmp) -
                  4.0 * d_c * f_c14_tmp * Q[3] * d_c14_tmp) +
                 d_c * c13_tmp * c_c14_tmp * p211) +
                8.0 * c * A[1] * c13_tmp * Q[0] * Q[3] * p211) -
               8.0 * b_c14_tmp * f_c14_tmp * c13_tmp * c24 * p211) +
              2.0 * b_c14_tmp * b_c * c_c14_tmp * Q[3] * R) +
             4.0 * A[2] * A[1] * b_c * Q[0] * c24 * R) -
            4.0 * f_c14_tmp * b_c * pow(Q[3], 3.0) * R) +
           c_c * c_c14_tmp * c24) /
              (pow(A[1], 4.0) * c_c) -
          0.25 * c13 * c15) +
         0.0625 * c17_tmp * c14) -
        0.01171875 * pow(c13, 4.0);
  c24 = (pow(c17, 3.0) + 13.5 * (c18 * c18)) - 36.0 * c19 * c17;
  c14_tmp = c17 * c17 + 12.0 * c19;
  c20.re = c24 * c24 - pow(c14_tmp, 3.0);
  c20.im = 0.0;
  b_sqrt(&c20);
  c20.re += c24;
  c20 = power(c20);
  /*  --- ramo p21: P1 e P2 usano ENTRAMBE p211 (+c3) --- */
  p211 = (A[2] * R + sqrt(R) * sqrt(b_c14_tmp * R + c13_tmp * Q[3])) / c13_tmp;
  /*  per P2: identico, p211 resta (a12*r11 + c3)/b11^2   <-- NON cambia */
  if (c20.im == 0.0) {
    c = c20.re / 3.0;
    b_c = 0.0;
  } else if (c20.re == 0.0) {
    c = 0.0;
    b_c = c20.im / 3.0;
  } else {
    c = c20.re / 3.0;
    b_c = c20.im / 3.0;
  }
  d_c14_tmp = 3.0 * c20.re;
  d_c = 3.0 * c20.im;
  if (d_c == 0.0) {
    c_c14_tmp = c14_tmp / d_c14_tmp;
    c19 = 0.0;
  } else if (d_c14_tmp == 0.0) {
    if (c14_tmp == 0.0) {
      c_c14_tmp = 0.0 / d_c;
      c19 = 0.0;
    } else {
      c_c14_tmp = 0.0;
      c19 = -(c14_tmp / d_c);
    }
  } else {
    c24 = fabs(d_c14_tmp);
    c19 = fabs(d_c);
    if (c24 > c19) {
      c19 = d_c / d_c14_tmp;
      c15 = d_c14_tmp + c19 * d_c;
      c_c14_tmp = c14_tmp / c15;
      c19 = (0.0 - c19 * c14_tmp) / c15;
    } else if (c19 == c24) {
      if (d_c14_tmp > 0.0) {
        c19 = 0.5;
      } else {
        c19 = -0.5;
      }
      c_c14_tmp = c14_tmp * c19 / c24;
      if (d_c > 0.0) {
        c19 = 0.5;
      } else {
        c19 = -0.5;
      }
      c19 = (0.0 - c14_tmp * c19) / c24;
    } else {
      c19 = d_c14_tmp / d_c;
      c15 = d_c + c19 * d_c14_tmp;
      c_c14_tmp = c19 * c14_tmp / c15;
      c19 = (0.0 - c14_tmp) / c15;
    }
  }
  SR1.re = (-(2.0 * c17) / 3.0 + c) + c_c14_tmp;
  SR1.im = b_c + c19;
  b_sqrt(&SR1);
  /*  --- ramo p22: P1 usa p221 = ++ --- */
  if (d_c == 0.0) {
    c17_tmp = c14_tmp / d_c14_tmp;
    d_c = 0.0;
  } else if (d_c14_tmp == 0.0) {
    if (c14_tmp == 0.0) {
      c17_tmp = 0.0 / d_c;
      d_c = 0.0;
    } else {
      c17_tmp = 0.0;
      d_c = -(c14_tmp / d_c);
    }
  } else {
    c24 = fabs(d_c14_tmp);
    c19 = fabs(d_c);
    if (c24 > c19) {
      c15 = d_c / d_c14_tmp;
      c19 = d_c14_tmp + c15 * d_c;
      c17_tmp = c14_tmp / c19;
      d_c = (0.0 - c15 * c14_tmp) / c19;
    } else if (c19 == c24) {
      if (d_c14_tmp > 0.0) {
        c19 = 0.5;
      } else {
        c19 = -0.5;
      }
      c17_tmp = c14_tmp * c19 / c24;
      if (d_c > 0.0) {
        c19 = 0.5;
      } else {
        c19 = -0.5;
      }
      d_c = (0.0 - c14_tmp * c19) / c24;
    } else {
      c15 = d_c14_tmp / d_c;
      c19 = d_c + c15 * d_c14_tmp;
      c17_tmp = c15 * c14_tmp / c19;
      d_c = (0.0 - c14_tmp) / c19;
    }
  }
  d_c14_tmp = 8.0 * c18;
  c15 = 4.0 * SR1.re;
  c_c14_tmp = 4.0 * SR1.im;
  if (c_c14_tmp == 0.0) {
    c15 = d_c14_tmp / c15;
    c_c14_tmp = 0.0;
  } else if (c15 == 0.0) {
    if (d_c14_tmp == 0.0) {
      c15 = 0.0 / c_c14_tmp;
      c_c14_tmp = 0.0;
    } else {
      c15 = 0.0;
      c_c14_tmp = -(d_c14_tmp / c_c14_tmp);
    }
  } else {
    c24 = fabs(c15);
    c19 = fabs(c_c14_tmp);
    if (c24 > c19) {
      c24 = c_c14_tmp / c15;
      c19 = c15 + c24 * c_c14_tmp;
      c15 = d_c14_tmp / c19;
      c_c14_tmp = (0.0 - c24 * d_c14_tmp) / c19;
    } else if (c19 == c24) {
      if (c15 > 0.0) {
        c19 = 0.5;
      } else {
        c19 = -0.5;
      }
      c15 = d_c14_tmp * c19 / c24;
      if (c_c14_tmp > 0.0) {
        c19 = 0.5;
      } else {
        c19 = -0.5;
      }
      c_c14_tmp = (0.0 - d_c14_tmp * c19) / c24;
    } else {
      c24 = c15 / c_c14_tmp;
      c19 = c_c14_tmp + c24 * c15;
      c15 = c24 * d_c14_tmp / c19;
      c_c14_tmp = (0.0 - d_c14_tmp) / c19;
    }
  }
  c20.re = ((-(4.0 * c17) / 3.0 - c) - c17_tmp) - c15;
  c20.im = ((0.0 - b_c) - d_c) - c_c14_tmp;
  b_sqrt(&c20);
  c20.re = (-c13 / 4.0 + 0.5 * SR1.re) + 0.5 * c20.re;
  c20.im = 0.5 * SR1.im + 0.5 * c20.im;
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
  c_c14_tmp = c15 * B[0];
  c19 = c15 * B[1];
  K[0] = (K[0] + c_c14_tmp * c24) + c19 * p211;
  K[1] = (K[1] + c_c14_tmp * p211) + c19 * c20.re;
}

/* End of code generation (closed_form_K.c) */
