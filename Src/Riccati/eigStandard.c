/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: eigStandard.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "eigStandard.h"
#include "rt_nonfinite.h"
#include "xdlahqr.h"
#include "xdtrevc3.h"
#include "xnrm2.h"
#include "xzgebal.h"
#include "xzgehrd.h"
#include "xzlascl.h"
#include "xzunghr.h"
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
void eigStandard(const double A[16], creal_T V[16], creal_T D[16])
{
  creal_T W[4];
  double b_A[16];
  double vr[16];
  double absxk;
  double anrm;
  int b_k;
  int i;
  int ihi;
  int k;
  bool exitg1;
  memcpy(&b_A[0], &A[0], 16U * sizeof(double));
  anrm = 0.0;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 16)) {
    absxk = fabs(A[k]);
    if (rtIsNaN(absxk)) {
      anrm = rtNaN;
      exitg1 = true;
    } else {
      if (absxk > anrm) {
        anrm = absxk;
      }
      k++;
    }
  }
  if (rtIsInf(anrm) || rtIsNaN(anrm)) {
    W[0].re = rtNaN;
    W[0].im = 0.0;
    W[1].re = rtNaN;
    W[1].im = 0.0;
    W[2].re = rtNaN;
    W[2].im = 0.0;
    W[3].re = rtNaN;
    W[3].im = 0.0;
    for (i = 0; i < 16; i++) {
      V[i].re = rtNaN;
      V[i].im = 0.0;
    }
  } else {
    double scale[4];
    double wi[4];
    double wr[4];
    double tau[3];
    double cscale;
    int ilo;
    int info;
    bool scalea;
    cscale = anrm;
    scalea = false;
    if ((anrm > 0.0) && (anrm < 6.7178761075670888E-139)) {
      scalea = true;
      cscale = 6.7178761075670888E-139;
      xzlascl(anrm, cscale, b_A);
    } else if (anrm > 1.4885657073574029E+138) {
      scalea = true;
      cscale = 1.4885657073574029E+138;
      xzlascl(anrm, cscale, b_A);
    }
    ilo = xzgebal(b_A, &ihi, scale);
    xzgehrd(b_A, ilo, ihi, tau);
    memcpy(&vr[0], &b_A[0], 16U * sizeof(double));
    xzunghr(ilo, ihi, vr, tau);
    info = xdlahqr(ilo, ihi, b_A, ilo, ihi, vr, wr, wi);
    if (info == 0) {
      double temp;
      xdtrevc3(b_A, vr);
      if (ilo != ihi) {
        for (i = ilo; i <= ihi; i++) {
          k = i + 12;
          for (b_k = i; b_k <= k; b_k += 4) {
            vr[b_k - 1] *= scale[i - 1];
          }
        }
      }
      k = ilo - 1;
      for (i = k; i >= 1; i--) {
        absxk = scale[i - 1];
        if ((int)absxk != i) {
          temp = vr[i - 1];
          vr[i - 1] = vr[(int)absxk - 1];
          vr[(int)absxk - 1] = temp;
          temp = vr[i + 3];
          vr[i + 3] = vr[(int)absxk + 3];
          vr[(int)absxk + 3] = temp;
          temp = vr[i + 7];
          vr[i + 7] = vr[(int)absxk + 7];
          vr[(int)absxk + 7] = temp;
          temp = vr[i + 11];
          vr[i + 11] = vr[(int)absxk + 11];
          vr[(int)absxk + 11] = temp;
        }
      }
      k = ihi + 1;
      for (i = k; i < 5; i++) {
        absxk = scale[i - 1];
        if ((int)absxk != i) {
          temp = vr[i - 1];
          vr[i - 1] = vr[(int)absxk - 1];
          vr[(int)absxk - 1] = temp;
          temp = vr[i + 3];
          vr[i + 3] = vr[(int)absxk + 3];
          vr[(int)absxk + 3] = temp;
          temp = vr[i + 7];
          vr[i + 7] = vr[(int)absxk + 7];
          vr[(int)absxk + 7] = temp;
          temp = vr[i + 11];
          vr[i + 11] = vr[(int)absxk + 11];
          vr[(int)absxk + 11] = temp;
        }
      }
      for (b_k = 0; b_k < 4; b_k++) {
        absxk = wi[b_k];
        if (!(absxk < 0.0)) {
          if ((b_k + 1 != 4) && (absxk > 0.0)) {
            double c;
            double f1_tmp;
            double g1_tmp;
            double smax;
            int a_tmp;
            int b_tmp;
            a_tmp = b_k << 2;
            absxk = fabs(xnrm2(4, vr, a_tmp + 1));
            b_tmp = (b_k + 1) << 2;
            temp = fabs(xnrm2(4, vr, b_tmp + 1));
            if (absxk < temp) {
              absxk /= temp;
              absxk = temp * sqrt(absxk * absxk + 1.0);
            } else if (absxk > temp) {
              temp /= absxk;
              absxk *= sqrt(temp * temp + 1.0);
            } else if (rtIsNaN(temp)) {
              absxk = rtNaN;
            } else {
              absxk *= 1.4142135623730951;
            }
            absxk = 1.0 / absxk;
            k = a_tmp + 4;
            for (i = a_tmp + 1; i <= k; i++) {
              vr[i - 1] *= absxk;
            }
            k = b_tmp + 4;
            for (i = b_tmp + 1; i <= k; i++) {
              vr[i - 1] *= absxk;
            }
            absxk = vr[a_tmp];
            temp = vr[b_tmp];
            scale[0] = absxk * absxk + temp * temp;
            absxk = vr[a_tmp + 1];
            temp = vr[b_tmp + 1];
            scale[1] = absxk * absxk + temp * temp;
            absxk = vr[a_tmp + 2];
            temp = vr[b_tmp + 2];
            scale[2] = absxk * absxk + temp * temp;
            absxk = vr[a_tmp + 3];
            temp = vr[b_tmp + 3];
            k = 0;
            smax = scale[0];
            if (scale[1] > scale[0]) {
              k = 1;
              smax = scale[1];
            }
            if (scale[2] > smax) {
              k = 2;
              smax = scale[2];
            }
            if (absxk * absxk + temp * temp > smax) {
              k = 3;
            }
            f1_tmp = vr[k + a_tmp];
            temp = fabs(f1_tmp);
            ihi = k + b_tmp;
            g1_tmp = vr[ihi];
            absxk = fabs(g1_tmp);
            if (g1_tmp == 0.0) {
              c = 1.0;
              smax = 0.0;
            } else if (f1_tmp == 0.0) {
              c = 0.0;
              if (g1_tmp >= 0.0) {
                smax = 1.0;
              } else {
                smax = -1.0;
              }
            } else if ((temp > 1.4916681462400413E-154) &&
                       (temp < 4.7403759540545887E+153) &&
                       (absxk > 1.4916681462400413E-154) &&
                       (absxk < 4.7403759540545887E+153)) {
              smax = sqrt(f1_tmp * f1_tmp + g1_tmp * g1_tmp);
              c = temp / smax;
              if (!(f1_tmp >= 0.0)) {
                smax = -smax;
              }
              smax = g1_tmp / smax;
            } else {
              absxk = fmin(4.49423283715579E+307,
                           fmax(2.2250738585072014E-308, fmax(temp, absxk)));
              temp = f1_tmp / absxk;
              absxk = g1_tmp / absxk;
              smax = sqrt(temp * temp + absxk * absxk);
              c = fabs(temp) / smax;
              if (!(f1_tmp >= 0.0)) {
                smax = -smax;
              }
              smax = absxk / smax;
            }
            absxk = c * vr[a_tmp] + smax * vr[b_tmp];
            vr[b_tmp] = c * vr[b_tmp] - smax * vr[a_tmp];
            vr[a_tmp] = absxk;
            absxk = vr[b_tmp + 1];
            temp = vr[a_tmp + 1];
            vr[b_tmp + 1] = c * absxk - smax * temp;
            vr[a_tmp + 1] = c * temp + smax * absxk;
            absxk = vr[b_tmp + 2];
            temp = vr[a_tmp + 2];
            vr[b_tmp + 2] = c * absxk - smax * temp;
            vr[a_tmp + 2] = c * temp + smax * absxk;
            absxk = vr[b_tmp + 3];
            temp = vr[a_tmp + 3];
            vr[b_tmp + 3] = c * absxk - smax * temp;
            vr[a_tmp + 3] = c * temp + smax * absxk;
            vr[ihi] = 0.0;
          } else {
            k = b_k << 2;
            absxk = 1.0 / xnrm2(4, vr, k + 1);
            ihi = k + 4;
            for (i = k + 1; i <= ihi; i++) {
              vr[i - 1] *= absxk;
            }
          }
        }
      }
      for (i = 0; i < 16; i++) {
        V[i].re = vr[i];
        V[i].im = 0.0;
      }
      for (i = 0; i < 3; i++) {
        if ((wi[i] > 0.0) && (wi[i + 1] < 0.0)) {
          k = i << 2;
          ihi = (i + 1) << 2;
          absxk = V[ihi].re;
          V[k].im = absxk;
          V[ihi].re = V[k].re;
          V[ihi].im = -absxk;
          absxk = V[ihi + 1].re;
          V[k + 1].im = absxk;
          V[ihi + 1].re = V[k + 1].re;
          V[ihi + 1].im = -absxk;
          absxk = V[ihi + 2].re;
          V[k + 2].im = absxk;
          V[ihi + 2].re = V[k + 2].re;
          V[ihi + 2].im = -absxk;
          absxk = V[ihi + 3].re;
          V[k + 3].im = absxk;
          V[ihi + 3].re = V[k + 3].re;
          V[ihi + 3].im = -absxk;
        }
      }
    } else {
      for (i = 0; i < 16; i++) {
        V[i].re = rtNaN;
        V[i].im = 0.0;
      }
    }
    if (scalea) {
      b_xzlascl(cscale, anrm, 4 - info, wr, info + 1);
      b_xzlascl(cscale, anrm, 4 - info, wi, info + 1);
      if (info != 0) {
        b_xzlascl(cscale, anrm, ilo - 1, wr, 1);
        b_xzlascl(cscale, anrm, ilo - 1, wi, 1);
      }
    }
    if (info != 0) {
      for (i = ilo; i <= info; i++) {
        wr[i - 1] = rtNaN;
        wi[i - 1] = 0.0;
      }
    }
    W[0].re = wr[0];
    W[0].im = wi[0];
    W[1].re = wr[1];
    W[1].im = wi[1];
    W[2].re = wr[2];
    W[2].im = wi[2];
    W[3].re = wr[3];
    W[3].im = wi[3];
  }
  memset(&D[0], 0, 16U * sizeof(creal_T));
  D[0] = W[0];
  D[5] = W[1];
  D[10] = W[2];
  D[15] = W[3];
}

/*
 * File trailer for eigStandard.c
 *
 * [EOF]
 */
