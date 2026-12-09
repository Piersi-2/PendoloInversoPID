/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: eig.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "eig.h"
#include "eigStandard.h"
#include "riccati_data.h"
#include "rt_nonfinite.h"
#include "xdlahqr.h"
#include "xzgehrd.h"
#include "xzlarfg.h"
#include "xzlascl.h"
#include "xzsteqr.h"
#include "xzunghr.h"
#include "xzungqr.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double A[16]
 *                creal_T V[16]
 *                creal_T D[16]
 * Return Type  : void
 */
void eig(const double A[16], creal_T V[16], creal_T D[16])
{
  double Q[16];
  double b_A[16];
  double e[3];
  double absx;
  int b_i;
  int ii;
  int k;
  bool iscale;
  iscale = true;
  for (k = 0; k < 16; k++) {
    if (iscale) {
      absx = A[k];
      if (rtIsInf(absx) || rtIsNaN(absx)) {
        iscale = false;
      }
    } else {
      iscale = false;
    }
  }
  if (!iscale) {
    for (k = 0; k < 16; k++) {
      V[k].re = rtNaN;
      V[k].im = 0.0;
      D[k].re = 0.0;
      D[k].im = 0.0;
    }
    D[0].re = rtNaN;
    D[0].im = 0.0;
    D[5].re = rtNaN;
    D[5].im = 0.0;
    D[10].re = rtNaN;
    D[10].im = 0.0;
    D[15].re = rtNaN;
    D[15].im = 0.0;
  } else {
    int exitg1;
    int i;
    int j;
    bool exitg2;
    iscale = true;
    j = 0;
    exitg2 = false;
    while ((!exitg2) && (j < 4)) {
      i = 0;
      do {
        exitg1 = 0;
        if (i <= j) {
          if (!(A[i + (j << 2)] == A[j + (i << 2)])) {
            iscale = false;
            exitg1 = 1;
          } else {
            i++;
          }
        } else {
          j++;
          exitg1 = 2;
        }
      } while (exitg1 == 0);
      if (exitg1 == 1) {
        exitg2 = true;
      }
    }
    if (iscale) {
      double a__4[4];
      double anrm;
      memcpy(&b_A[0], &A[0], 16U * sizeof(double));
      anrm = 0.0;
      j = 0;
      exitg2 = false;
      while ((!exitg2) && (j < 4)) {
        i = 0;
        do {
          exitg1 = 0;
          if (i <= j) {
            absx = fabs(A[i + (j << 2)]);
            if (rtIsNaN(absx)) {
              anrm = rtNaN;
              exitg1 = 1;
            } else {
              if (absx > anrm) {
                anrm = absx;
              }
              i++;
            }
          } else {
            j++;
            exitg1 = 2;
          }
        } while (exitg1 == 0);
        if (exitg1 == 1) {
          exitg2 = true;
        }
      }
      if (rtIsInf(anrm) || rtIsNaN(anrm)) {
        a__4[0] = rtNaN;
        a__4[1] = rtNaN;
        a__4[2] = rtNaN;
        a__4[3] = rtNaN;
        for (k = 0; k < 16; k++) {
          b_A[k] = rtNaN;
        }
      } else {
        double tau[3];
        iscale = false;
        if ((anrm > 0.0) && (anrm < 1.0010415475915505E-146)) {
          iscale = true;
          anrm = 1.0010415475915505E-146 / anrm;
          xzlascl(1.0, anrm, b_A);
        } else if (anrm > 9.9895953610111751E+145) {
          iscale = true;
          anrm = 9.9895953610111751E+145 / anrm;
          xzlascl(1.0, anrm, b_A);
        }
        for (b_i = 0; b_i < 3; b_i++) {
          double taui;
          int e_tmp_tmp;
          int ia0_tmp;
          ia0_tmp = b_i << 2;
          e_tmp_tmp = b_i + ia0_tmp;
          e[b_i] = b_A[e_tmp_tmp + 1];
          j = b_i + 3;
          if (j > 4) {
            j = 4;
          }
          taui = xzlarfg(3 - b_i, &e[b_i], b_A, ia0_tmp + j);
          if (taui != 0.0) {
            double temp1;
            double temp2;
            int b_tau_tmp;
            int c_i;
            int sgn;
            int tau_tmp;
            b_A[e_tmp_tmp + 1] = 1.0;
            for (k = b_i + 1; k < 4; k++) {
              tau[k - 1] = 0.0;
            }
            i = 2 - b_i;
            j = 4 - b_i;
            for (k = 0; k <= i; k++) {
              sgn = b_i + k;
              temp1 = taui * b_A[(sgn + ia0_tmp) + 1];
              temp2 = 0.0;
              tau_tmp = (sgn + 1) << 2;
              tau[sgn] += temp1 * b_A[(sgn + tau_tmp) + 1];
              c_i = k + 2;
              for (ii = c_i; ii < j; ii++) {
                b_tau_tmp = b_i + ii;
                absx = b_A[b_tau_tmp + tau_tmp];
                tau[b_tau_tmp - 1] += temp1 * absx;
                temp2 += absx * b_A[b_tau_tmp + ia0_tmp];
              }
              tau[sgn] += taui * temp2;
            }
            i = 2 - b_i;
            absx = 0.0;
            for (k = 0; k <= i; k++) {
              absx += tau[b_i + k] * b_A[(e_tmp_tmp + k) + 1];
            }
            absx *= -0.5 * taui;
            if (!(absx == 0.0)) {
              i = 3 - b_i;
              for (k = 0; k < i; k++) {
                j = b_i + k;
                tau[j] += absx * b_A[(e_tmp_tmp + k) + 1];
              }
            }
            tau_tmp = 2 - b_i;
            c_i = 4 - b_i;
            for (ii = 0; ii <= tau_tmp; ii++) {
              i = b_i + ii;
              temp1 = b_A[(i + ia0_tmp) + 1];
              temp2 = tau[i];
              absx = temp2 * temp1;
              b_tau_tmp = (i + 1) << 2;
              i = (i + b_tau_tmp) + 1;
              b_A[i] = (b_A[i] - absx) - absx;
              i = ii + 2;
              for (k = i; k < c_i; k++) {
                j = b_i + k;
                sgn = j + b_tau_tmp;
                b_A[sgn] =
                    (b_A[sgn] - tau[j - 1] * temp1) - b_A[j + ia0_tmp] * temp2;
              }
            }
          }
          b_A[e_tmp_tmp + 1] = e[b_i];
          a__4[b_i] = b_A[e_tmp_tmp];
          tau[b_i] = taui;
        }
        a__4[3] = b_A[15];
        for (k = 2; k >= 0; k--) {
          j = (k + 1) << 2;
          b_A[j] = 0.0;
          i = k + 3;
          for (ii = i; ii < 5; ii++) {
            b_A[(ii + j) - 1] = b_A[(ii + (k << 2)) - 1];
          }
        }
        b_A[0] = 1.0;
        b_A[1] = 0.0;
        b_A[2] = 0.0;
        b_A[3] = 0.0;
        xzungqr(3, 3, 3, b_A, 6, tau, 1);
        j = xzsteqr(a__4, e, b_A);
        if (j != 0) {
          a__4[0] = rtNaN;
          a__4[1] = rtNaN;
          a__4[2] = rtNaN;
          a__4[3] = rtNaN;
          for (k = 0; k < 16; k++) {
            b_A[k] = rtNaN;
          }
        } else if (iscale) {
          absx = 1.0 / anrm;
          a__4[0] *= absx;
          a__4[1] *= absx;
          a__4[2] *= absx;
          a__4[3] *= absx;
        }
      }
      memset(&D[0], 0, 16U * sizeof(creal_T));
      D[0].re = a__4[0];
      D[0].im = 0.0;
      D[5].re = a__4[1];
      D[5].im = 0.0;
      D[10].re = a__4[2];
      D[10].im = 0.0;
      D[15].re = a__4[3];
      D[15].im = 0.0;
      for (k = 0; k < 16; k++) {
        V[k].re = b_A[k];
        V[k].im = 0.0;
      }
    } else {
      iscale = true;
      j = 0;
      exitg2 = false;
      while ((!exitg2) && (j < 4)) {
        i = 0;
        do {
          exitg1 = 0;
          if (i <= j) {
            if (!(A[i + (j << 2)] == -A[j + (i << 2)])) {
              iscale = false;
              exitg1 = 1;
            } else {
              i++;
            }
          } else {
            j++;
            exitg1 = 2;
          }
        } while (exitg1 == 0);
        if (exitg1 == 1) {
          exitg2 = true;
        }
      }
      if (iscale) {
        double a__4[4];
        double wi[4];
        double tau[3];
        int sgn;
        memcpy(&b_A[0], &A[0], 16U * sizeof(double));
        xzgehrd(b_A, 1, 4, tau);
        memcpy(&Q[0], &b_A[0], 16U * sizeof(double));
        xzunghr(1, 4, Q, tau);
        sgn = xdlahqr(1, 4, b_A, 1, 4, Q, a__4, wi);
        memset(&D[0], 0, 16U * sizeof(creal_T));
        j = (unsigned char)sgn;
        for (k = 0; k < j; k++) {
          i = k + (k << 2);
          D[i].re = rtNaN;
          D[i].im = 0.0;
        }
        j = sgn + 1;
        for (k = j; k < 5; k++) {
          i = (k + ((k - 1) << 2)) - 1;
          D[i].re = 0.0;
          D[i].im = wi[k - 1];
        }
        if (sgn == 0) {
          for (k = 0; k < 16; k++) {
            V[k].re = Q[k];
            V[k].im = 0.0;
          }
          j = 1;
          do {
            exitg1 = 0;
            if (j <= 4) {
              if (j != 4) {
                i = (j - 1) << 2;
                absx = b_A[j + i];
                if (absx != 0.0) {
                  double temp1;
                  int tau_tmp;
                  if (absx < 0.0) {
                    sgn = 1;
                  } else {
                    sgn = -1;
                  }
                  absx = V[i].re;
                  tau_tmp = j << 2;
                  temp1 = (double)sgn * V[tau_tmp].re;
                  if (temp1 == 0.0) {
                    V[i].re = absx / 1.4142135623730951;
                    V[i].im = 0.0;
                  } else if (absx == 0.0) {
                    V[i].re = 0.0;
                    V[i].im = temp1 / 1.4142135623730951;
                  } else {
                    V[i].re = absx / 1.4142135623730951;
                    V[i].im = temp1 / 1.4142135623730951;
                  }
                  V[tau_tmp].re = V[i].re;
                  V[tau_tmp].im = -V[i].im;
                  absx = V[i + 1].re;
                  temp1 = (double)sgn * V[tau_tmp + 1].re;
                  if (temp1 == 0.0) {
                    V[i + 1].re = absx / 1.4142135623730951;
                    V[i + 1].im = 0.0;
                  } else if (absx == 0.0) {
                    V[i + 1].re = 0.0;
                    V[i + 1].im = temp1 / 1.4142135623730951;
                  } else {
                    V[i + 1].re = absx / 1.4142135623730951;
                    V[i + 1].im = temp1 / 1.4142135623730951;
                  }
                  V[tau_tmp + 1].re = V[i + 1].re;
                  V[tau_tmp + 1].im = -V[i + 1].im;
                  absx = V[i + 2].re;
                  temp1 = (double)sgn * V[tau_tmp + 2].re;
                  if (temp1 == 0.0) {
                    V[i + 2].re = absx / 1.4142135623730951;
                    V[i + 2].im = 0.0;
                  } else if (absx == 0.0) {
                    V[i + 2].re = 0.0;
                    V[i + 2].im = temp1 / 1.4142135623730951;
                  } else {
                    V[i + 2].re = absx / 1.4142135623730951;
                    V[i + 2].im = temp1 / 1.4142135623730951;
                  }
                  V[tau_tmp + 2].re = V[i + 2].re;
                  V[tau_tmp + 2].im = -V[i + 2].im;
                  absx = V[i + 3].re;
                  temp1 = (double)sgn * V[tau_tmp + 3].re;
                  if (temp1 == 0.0) {
                    V[i + 3].re = absx / 1.4142135623730951;
                    V[i + 3].im = 0.0;
                  } else if (absx == 0.0) {
                    V[i + 3].re = 0.0;
                    V[i + 3].im = temp1 / 1.4142135623730951;
                  } else {
                    V[i + 3].re = absx / 1.4142135623730951;
                    V[i + 3].im = temp1 / 1.4142135623730951;
                  }
                  V[tau_tmp + 3].re = V[i + 3].re;
                  V[tau_tmp + 3].im = -V[i + 3].im;
                  j += 2;
                } else {
                  j++;
                }
              } else {
                j++;
              }
            } else {
              exitg1 = 1;
            }
          } while (exitg1 == 0);
        } else {
          for (k = 0; k < 16; k++) {
            V[k].re = rtNaN;
            V[k].im = 0.0;
          }
        }
      } else {
        eigStandard(A, V, D);
      }
    }
  }
}

/*
 * File trailer for eig.c
 *
 * [EOF]
 */
