/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: mrdivide_helper.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "mrdivide_helper.h"
#include "riccati_data.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : const creal_T A[4]
 *                const creal_T B[4]
 *                creal_T Y[4]
 * Return Type  : void
 */
void b_mrdiv(const creal_T A[4], const creal_T B[4], creal_T Y[4])
{
  double Y_re_tmp;
  double a21_im;
  double a21_re;
  double a21_re_tmp;
  double a22_im;
  double a22_re;
  double ai;
  double ar;
  double b_Y_re_tmp;
  double b_a21_re_tmp;
  double b_ar;
  double bi;
  double bim;
  double br;
  int c_Y_re_tmp;
  int r1;
  int r2;
  if (fabs(B[1].re) + fabs(B[1].im) > fabs(B[0].re) + fabs(B[0].im)) {
    r1 = 1;
    r2 = 0;
  } else {
    r1 = 0;
    r2 = 1;
  }
  ar = B[r2].re;
  ai = B[r2].im;
  br = B[r1].re;
  bi = B[r1].im;
  if (bi == 0.0) {
    if (ai == 0.0) {
      a21_re = ar / br;
      a21_im = 0.0;
    } else if (ar == 0.0) {
      a21_re = 0.0;
      a21_im = ai / br;
    } else {
      a21_re = ar / br;
      a21_im = ai / br;
    }
  } else if (br == 0.0) {
    if (ar == 0.0) {
      a21_re = ai / bi;
      a21_im = 0.0;
    } else if (ai == 0.0) {
      a21_re = 0.0;
      a21_im = -(ar / bi);
    } else {
      a21_re = ai / bi;
      a21_im = -(ar / bi);
    }
  } else {
    bim = fabs(br);
    Y_re_tmp = fabs(bi);
    if (bim > Y_re_tmp) {
      Y_re_tmp = bi / br;
      b_Y_re_tmp = br + Y_re_tmp * bi;
      a21_re = (ar + Y_re_tmp * ai) / b_Y_re_tmp;
      a21_im = (ai - Y_re_tmp * ar) / b_Y_re_tmp;
    } else if (Y_re_tmp == bim) {
      if (br > 0.0) {
        Y_re_tmp = 0.5;
      } else {
        Y_re_tmp = -0.5;
      }
      if (bi > 0.0) {
        b_Y_re_tmp = 0.5;
      } else {
        b_Y_re_tmp = -0.5;
      }
      a21_re = (ar * Y_re_tmp + ai * b_Y_re_tmp) / bim;
      a21_im = (ai * Y_re_tmp - ar * b_Y_re_tmp) / bim;
    } else {
      Y_re_tmp = br / bi;
      b_Y_re_tmp = bi + Y_re_tmp * br;
      a21_re = (Y_re_tmp * ar + ai) / b_Y_re_tmp;
      a21_im = (Y_re_tmp * ai - ar) / b_Y_re_tmp;
    }
  }
  a21_re_tmp = B[r1 + 2].im;
  b_a21_re_tmp = B[r1 + 2].re;
  a22_re = B[r2 + 2].re - (a21_re * b_a21_re_tmp - a21_im * a21_re_tmp);
  a22_im = B[r2 + 2].im - (a21_re * a21_re_tmp + a21_im * b_a21_re_tmp);
  if (bi == 0.0) {
    if (A[0].im == 0.0) {
      c_Y_re_tmp = r1 << 1;
      Y[c_Y_re_tmp].re = A[0].re / br;
      Y[c_Y_re_tmp].im = 0.0;
    } else if (A[0].re == 0.0) {
      c_Y_re_tmp = r1 << 1;
      Y[c_Y_re_tmp].re = 0.0;
      Y[c_Y_re_tmp].im = A[0].im / br;
    } else {
      c_Y_re_tmp = r1 << 1;
      Y[c_Y_re_tmp].re = A[0].re / br;
      Y[c_Y_re_tmp].im = A[0].im / br;
    }
  } else if (br == 0.0) {
    if (A[0].re == 0.0) {
      c_Y_re_tmp = r1 << 1;
      Y[c_Y_re_tmp].re = A[0].im / bi;
      Y[c_Y_re_tmp].im = 0.0;
    } else if (A[0].im == 0.0) {
      c_Y_re_tmp = r1 << 1;
      Y[c_Y_re_tmp].re = 0.0;
      Y[c_Y_re_tmp].im = -(A[0].re / bi);
    } else {
      c_Y_re_tmp = r1 << 1;
      Y[c_Y_re_tmp].re = A[0].im / bi;
      Y[c_Y_re_tmp].im = -(A[0].re / bi);
    }
  } else {
    ai = fabs(br);
    bim = fabs(bi);
    if (ai > bim) {
      Y_re_tmp = bi / br;
      b_Y_re_tmp = br + Y_re_tmp * bi;
      c_Y_re_tmp = r1 << 1;
      Y[c_Y_re_tmp].re = (A[0].re + Y_re_tmp * A[0].im) / b_Y_re_tmp;
      Y[c_Y_re_tmp].im = (A[0].im - Y_re_tmp * A[0].re) / b_Y_re_tmp;
    } else if (bim == ai) {
      if (br > 0.0) {
        bim = 0.5;
      } else {
        bim = -0.5;
      }
      if (bi > 0.0) {
        ar = 0.5;
      } else {
        ar = -0.5;
      }
      c_Y_re_tmp = r1 << 1;
      Y[c_Y_re_tmp].re = (A[0].re * bim + A[0].im * ar) / ai;
      Y[c_Y_re_tmp].im = (A[0].im * bim - A[0].re * ar) / ai;
    } else {
      Y_re_tmp = br / bi;
      b_Y_re_tmp = bi + Y_re_tmp * br;
      c_Y_re_tmp = r1 << 1;
      Y[c_Y_re_tmp].re = (Y_re_tmp * A[0].re + A[0].im) / b_Y_re_tmp;
      Y[c_Y_re_tmp].im = (Y_re_tmp * A[0].im - A[0].re) / b_Y_re_tmp;
    }
  }
  r1 <<= 1;
  Y_re_tmp = Y[r1].re;
  b_Y_re_tmp = Y[r1].im;
  b_ar = A[2].re - (Y_re_tmp * b_a21_re_tmp - b_Y_re_tmp * a21_re_tmp);
  b_Y_re_tmp = A[2].im - (Y_re_tmp * a21_re_tmp + b_Y_re_tmp * b_a21_re_tmp);
  if (a22_im == 0.0) {
    if (b_Y_re_tmp == 0.0) {
      c_Y_re_tmp = r2 << 1;
      Y[c_Y_re_tmp].re = b_ar / a22_re;
      Y[c_Y_re_tmp].im = 0.0;
    } else if (b_ar == 0.0) {
      c_Y_re_tmp = r2 << 1;
      Y[c_Y_re_tmp].re = 0.0;
      Y[c_Y_re_tmp].im = b_Y_re_tmp / a22_re;
    } else {
      c_Y_re_tmp = r2 << 1;
      Y[c_Y_re_tmp].re = b_ar / a22_re;
      Y[c_Y_re_tmp].im = b_Y_re_tmp / a22_re;
    }
  } else if (a22_re == 0.0) {
    if (b_ar == 0.0) {
      c_Y_re_tmp = r2 << 1;
      Y[c_Y_re_tmp].re = b_Y_re_tmp / a22_im;
      Y[c_Y_re_tmp].im = 0.0;
    } else if (b_Y_re_tmp == 0.0) {
      c_Y_re_tmp = r2 << 1;
      Y[c_Y_re_tmp].re = 0.0;
      Y[c_Y_re_tmp].im = -(b_ar / a22_im);
    } else {
      c_Y_re_tmp = r2 << 1;
      Y[c_Y_re_tmp].re = b_Y_re_tmp / a22_im;
      Y[c_Y_re_tmp].im = -(b_ar / a22_im);
    }
  } else {
    Y_re_tmp = fabs(a22_re);
    bim = fabs(a22_im);
    if (Y_re_tmp > bim) {
      ar = a22_im / a22_re;
      ai = a22_re + ar * a22_im;
      c_Y_re_tmp = r2 << 1;
      Y[c_Y_re_tmp].re = (b_ar + ar * b_Y_re_tmp) / ai;
      Y[c_Y_re_tmp].im = (b_Y_re_tmp - ar * b_ar) / ai;
    } else if (bim == Y_re_tmp) {
      if (a22_re > 0.0) {
        ar = 0.5;
      } else {
        ar = -0.5;
      }
      if (a22_im > 0.0) {
        ai = 0.5;
      } else {
        ai = -0.5;
      }
      c_Y_re_tmp = r2 << 1;
      Y[c_Y_re_tmp].re = (b_ar * ar + b_Y_re_tmp * ai) / Y_re_tmp;
      Y[c_Y_re_tmp].im = (b_Y_re_tmp * ar - b_ar * ai) / Y_re_tmp;
    } else {
      ar = a22_re / a22_im;
      ai = a22_im + ar * a22_re;
      c_Y_re_tmp = r2 << 1;
      Y[c_Y_re_tmp].re = (ar * b_ar + b_Y_re_tmp) / ai;
      Y[c_Y_re_tmp].im = (ar * b_Y_re_tmp - b_ar) / ai;
    }
  }
  c_Y_re_tmp = r2 << 1;
  Y_re_tmp = Y[c_Y_re_tmp].re;
  b_Y_re_tmp = Y[c_Y_re_tmp].im;
  Y[r1].re -= Y_re_tmp * a21_re - b_Y_re_tmp * a21_im;
  Y[r1].im -= Y_re_tmp * a21_im + b_Y_re_tmp * a21_re;
  if (bi == 0.0) {
    if (A[1].im == 0.0) {
      Y[r1 + 1].re = A[1].re / br;
      Y[r1 + 1].im = 0.0;
    } else if (A[1].re == 0.0) {
      Y[r1 + 1].re = 0.0;
      Y[r1 + 1].im = A[1].im / br;
    } else {
      Y[r1 + 1].re = A[1].re / br;
      Y[r1 + 1].im = A[1].im / br;
    }
  } else if (br == 0.0) {
    if (A[1].re == 0.0) {
      Y[r1 + 1].re = A[1].im / bi;
      Y[r1 + 1].im = 0.0;
    } else if (A[1].im == 0.0) {
      Y[r1 + 1].re = 0.0;
      Y[r1 + 1].im = -(A[1].re / bi);
    } else {
      Y[r1 + 1].re = A[1].im / bi;
      Y[r1 + 1].im = -(A[1].re / bi);
    }
  } else {
    ai = fabs(br);
    bim = fabs(bi);
    if (ai > bim) {
      Y_re_tmp = bi / br;
      b_Y_re_tmp = br + Y_re_tmp * bi;
      Y[r1 + 1].re = (A[1].re + Y_re_tmp * A[1].im) / b_Y_re_tmp;
      Y[r1 + 1].im = (A[1].im - Y_re_tmp * A[1].re) / b_Y_re_tmp;
    } else if (bim == ai) {
      if (br > 0.0) {
        bim = 0.5;
      } else {
        bim = -0.5;
      }
      if (bi > 0.0) {
        ar = 0.5;
      } else {
        ar = -0.5;
      }
      Y[r1 + 1].re = (A[1].re * bim + A[1].im * ar) / ai;
      Y[r1 + 1].im = (A[1].im * bim - A[1].re * ar) / ai;
    } else {
      Y_re_tmp = br / bi;
      b_Y_re_tmp = bi + Y_re_tmp * br;
      Y[r1 + 1].re = (Y_re_tmp * A[1].re + A[1].im) / b_Y_re_tmp;
      Y[r1 + 1].im = (Y_re_tmp * A[1].im - A[1].re) / b_Y_re_tmp;
    }
  }
  Y_re_tmp = Y[r1 + 1].re;
  b_Y_re_tmp = Y[r1 + 1].im;
  b_ar = A[3].re - (Y_re_tmp * b_a21_re_tmp - b_Y_re_tmp * a21_re_tmp);
  b_Y_re_tmp = A[3].im - (Y_re_tmp * a21_re_tmp + b_Y_re_tmp * b_a21_re_tmp);
  if (a22_im == 0.0) {
    if (b_Y_re_tmp == 0.0) {
      Y[c_Y_re_tmp + 1].re = b_ar / a22_re;
      Y[c_Y_re_tmp + 1].im = 0.0;
    } else if (b_ar == 0.0) {
      Y[c_Y_re_tmp + 1].re = 0.0;
      Y[c_Y_re_tmp + 1].im = b_Y_re_tmp / a22_re;
    } else {
      Y[c_Y_re_tmp + 1].re = b_ar / a22_re;
      Y[c_Y_re_tmp + 1].im = b_Y_re_tmp / a22_re;
    }
  } else if (a22_re == 0.0) {
    if (b_ar == 0.0) {
      Y[c_Y_re_tmp + 1].re = b_Y_re_tmp / a22_im;
      Y[c_Y_re_tmp + 1].im = 0.0;
    } else if (b_Y_re_tmp == 0.0) {
      Y[c_Y_re_tmp + 1].re = 0.0;
      Y[c_Y_re_tmp + 1].im = -(b_ar / a22_im);
    } else {
      Y[c_Y_re_tmp + 1].re = b_Y_re_tmp / a22_im;
      Y[c_Y_re_tmp + 1].im = -(b_ar / a22_im);
    }
  } else {
    Y_re_tmp = fabs(a22_re);
    bim = fabs(a22_im);
    if (Y_re_tmp > bim) {
      ar = a22_im / a22_re;
      ai = a22_re + ar * a22_im;
      Y[c_Y_re_tmp + 1].re = (b_ar + ar * b_Y_re_tmp) / ai;
      Y[c_Y_re_tmp + 1].im = (b_Y_re_tmp - ar * b_ar) / ai;
    } else if (bim == Y_re_tmp) {
      if (a22_re > 0.0) {
        ar = 0.5;
      } else {
        ar = -0.5;
      }
      if (a22_im > 0.0) {
        ai = 0.5;
      } else {
        ai = -0.5;
      }
      Y[c_Y_re_tmp + 1].re = (b_ar * ar + b_Y_re_tmp * ai) / Y_re_tmp;
      Y[c_Y_re_tmp + 1].im = (b_Y_re_tmp * ar - b_ar * ai) / Y_re_tmp;
    } else {
      ar = a22_re / a22_im;
      ai = a22_im + ar * a22_re;
      Y[c_Y_re_tmp + 1].re = (ar * b_ar + b_Y_re_tmp) / ai;
      Y[c_Y_re_tmp + 1].im = (ar * b_Y_re_tmp - b_ar) / ai;
    }
  }
  Y_re_tmp = Y[c_Y_re_tmp + 1].re;
  b_Y_re_tmp = Y[c_Y_re_tmp + 1].im;
  Y[r1 + 1].re -= Y_re_tmp * a21_re - b_Y_re_tmp * a21_im;
  Y[r1 + 1].im -= Y_re_tmp * a21_im + b_Y_re_tmp * a21_re;
}

/*
 * Arguments    : const double A[4]
 *                const double B[4]
 *                double Y[4]
 * Return Type  : void
 */
void mrdiv(const double A[4], const double B[4], double Y[4])
{
  double a21;
  double a22;
  double a22_tmp;
  int Y_tmp;
  int r1;
  int r2;
  if (fabs(B[1]) > fabs(B[0])) {
    r1 = 1;
    r2 = 0;
  } else {
    r1 = 0;
    r2 = 1;
  }
  a21 = B[r2] / B[r1];
  a22_tmp = B[r1 + 2];
  a22 = B[r2 + 2] - a21 * a22_tmp;
  Y_tmp = r1 << 1;
  Y[Y_tmp] = A[0] / B[r1];
  r2 <<= 1;
  Y[r2] = (A[2] - Y[Y_tmp] * a22_tmp) / a22;
  Y[Y_tmp] -= Y[r2] * a21;
  Y[Y_tmp + 1] = A[1] / B[r1];
  Y[r2 + 1] = (A[3] - Y[Y_tmp + 1] * a22_tmp) / a22;
  Y[Y_tmp + 1] -= Y[r2 + 1] * a21;
}

/*
 * File trailer for mrdivide_helper.c
 *
 * [EOF]
 */
