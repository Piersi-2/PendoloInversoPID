/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: sort.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "sort.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : double x[4]
 *                int idx[4]
 * Return Type  : void
 */
void sort(double x[4], int idx[4])
{
  double x4[4];
  double xwork[4];
  int ib;
  int itmp;
  int k;
  int nNaNs;
  int nNonNaN;
  signed char idx4[4];
  idx[0] = 0;
  x4[0] = 0.0;
  idx4[0] = 0;
  idx[1] = 0;
  x4[1] = 0.0;
  idx4[1] = 0;
  idx[2] = 0;
  x4[2] = 0.0;
  idx4[2] = 0;
  idx[3] = 0;
  x4[3] = 0.0;
  idx4[3] = 0;
  nNaNs = -3;
  ib = 0;
  if (rtIsNaN(x[0])) {
    idx[3] = 1;
    xwork[3] = x[0];
    nNaNs = -2;
  } else {
    ib = 1;
    idx4[0] = 1;
    x4[0] = x[0];
  }
  if (rtIsNaN(x[1])) {
    idx[-nNaNs] = 2;
    xwork[-nNaNs] = x[1];
    nNaNs++;
  } else {
    ib++;
    idx4[ib - 1] = 2;
    x4[ib - 1] = x[1];
  }
  if (rtIsNaN(x[2])) {
    idx[-nNaNs] = 3;
    xwork[-nNaNs] = x[2];
    nNaNs++;
  } else {
    ib++;
    idx4[ib - 1] = 3;
    x4[ib - 1] = x[2];
  }
  if (rtIsNaN(x[3])) {
    idx[-nNaNs] = 4;
    xwork[-nNaNs] = x[3];
    nNaNs++;
  } else {
    ib++;
    idx4[ib - 1] = 4;
    x4[ib - 1] = x[3];
    if (ib == 4) {
      double d;
      double d1;
      int i;
      int i1;
      int i4;
      if (x4[0] >= x4[1]) {
        ib = 1;
        itmp = 2;
      } else {
        ib = 2;
        itmp = 1;
      }
      if (x4[2] >= x4[3]) {
        nNonNaN = 3;
        i4 = 4;
      } else {
        nNonNaN = 4;
        i4 = 3;
      }
      d = x4[ib - 1];
      d1 = x4[nNonNaN - 1];
      if (d >= d1) {
        if (x4[itmp - 1] >= d1) {
          i = ib;
          i1 = itmp;
          ib = nNonNaN;
          itmp = i4;
        } else if (x4[itmp - 1] >= x4[i4 - 1]) {
          i = ib;
          i1 = nNonNaN;
          ib = itmp;
          itmp = i4;
        } else {
          i = ib;
          i1 = nNonNaN;
          ib = i4;
        }
      } else if (d >= x4[i4 - 1]) {
        if (x4[itmp - 1] >= x4[i4 - 1]) {
          i = nNonNaN;
          i1 = ib;
          ib = itmp;
          itmp = i4;
        } else {
          i = nNonNaN;
          i1 = ib;
          ib = i4;
        }
      } else {
        i = nNonNaN;
        i1 = i4;
      }
      idx[-(nNaNs + 3)] = idx4[i - 1];
      idx[-(nNaNs + 2)] = idx4[i1 - 1];
      idx[-(nNaNs + 1)] = idx4[ib - 1];
      idx[-nNaNs] = idx4[itmp - 1];
      x[-(nNaNs + 3)] = x4[i - 1];
      x[-(nNaNs + 2)] = x4[i1 - 1];
      x[-(nNaNs + 1)] = x4[ib - 1];
      x[-nNaNs] = x4[itmp - 1];
      ib = 0;
    }
  }
  if (ib > 0) {
    signed char perm[4];
    perm[1] = 0;
    perm[2] = 0;
    perm[3] = 0;
    if (ib == 1) {
      perm[0] = 1;
    } else if (ib == 2) {
      if (x4[0] >= x4[1]) {
        perm[0] = 1;
        perm[1] = 2;
      } else {
        perm[0] = 2;
        perm[1] = 1;
      }
    } else if (x4[0] >= x4[1]) {
      if (x4[1] >= x4[2]) {
        perm[0] = 1;
        perm[1] = 2;
        perm[2] = 3;
      } else if (x4[0] >= x4[2]) {
        perm[0] = 1;
        perm[1] = 3;
        perm[2] = 2;
      } else {
        perm[0] = 3;
        perm[1] = 1;
        perm[2] = 2;
      }
    } else if (x4[0] >= x4[2]) {
      perm[0] = 2;
      perm[1] = 1;
      perm[2] = 3;
    } else if (x4[1] >= x4[2]) {
      perm[0] = 2;
      perm[1] = 3;
      perm[2] = 1;
    } else {
      perm[0] = 3;
      perm[1] = 2;
      perm[2] = 1;
    }
    for (k = 0; k < ib; k++) {
      nNonNaN = ((k - nNaNs) - ib) + 1;
      itmp = perm[k];
      idx[nNonNaN] = idx4[itmp - 1];
      x[nNonNaN] = x4[itmp - 1];
    }
  }
  ib = ((nNaNs + 3) >> 1) + 1;
  for (k = 0; k <= ib - 2; k++) {
    nNonNaN = (k - nNaNs) + 1;
    itmp = idx[nNonNaN];
    idx[nNonNaN] = idx[3 - k];
    idx[3 - k] = itmp;
    x[nNonNaN] = xwork[3 - k];
    x[3 - k] = xwork[nNonNaN];
  }
  if (((unsigned int)(nNaNs + 3) & 1U) != 0U) {
    ib -= nNaNs;
    x[ib] = xwork[ib];
  }
  idx4[0] = 0;
  idx4[1] = 0;
  idx4[2] = 0;
  idx4[3] = 0;
  nNonNaN = 1 - nNaNs;
  if (1 - nNaNs > 1) {
    idx4[0] = 0;
    idx4[1] = 0;
    idx4[2] = 0;
    idx4[3] = 0;
  }
  if ((nNaNs + 3 > 0) && (1 - nNaNs > 0)) {
    for (k = 0; k <= nNaNs + 2; k++) {
      ib = (k - nNaNs) + 1;
      xwork[k] = x[ib];
      idx4[k] = (signed char)idx[ib];
    }
    for (k = nNonNaN; k >= 1; k--) {
      ib = (nNaNs + k) + 2;
      x[ib] = x[k - 1];
      idx[ib] = idx[k - 1];
    }
    for (k = 0; k <= nNaNs + 2; k++) {
      x[k] = xwork[k];
      idx[k] = idx4[k];
    }
  }
}

/*
 * File trailer for sort.c
 *
 * [EOF]
 */
