/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: SchurLaub.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "SchurLaub.h"
#include "eye.h"
#include "kron.h"
#include "mldivide.h"
#include "mrdivide_helper.h"
#include "qr.h"
#include "rt_nonfinite.h"
#include "schur.h"
#include <string.h>

/* Function Declarations */
static int binary_expand_op(double in1_data[], const double in2_data[],
                            const int in2_size[2], const double in3_data[],
                            const int in3_size[2], const double in4[16],
                            int in5, int in6, int in7, int in8);

/* Function Definitions */
/*
 * Arguments    : double in1_data[]
 *                const double in2_data[]
 *                const int in2_size[2]
 *                const double in3_data[]
 *                const int in3_size[2]
 *                const double in4[16]
 *                int in5
 *                int in6
 *                int in7
 *                int in8
 * Return Type  : int
 */
static int binary_expand_op(double in1_data[], const double in2_data[],
                            const int in2_size[2], const double in3_data[],
                            const int in3_size[2], const double in4[16],
                            int in5, int in6, int in7, int in8)
{
  double b_in2_data[64];
  double in4_data[16];
  int b_in2_size[2];
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int i1;
  int in1_size;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  loop_ub = in6 - in5;
  b_loop_ub = in8 - in7;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in4_data[i1 + loop_ub * i] = in4[(in5 + i1) + ((in7 + i) << 2)];
    }
  }
  if (in3_size[0] == 1) {
    in1_size = in2_size[0];
  } else {
    in1_size = in3_size[0];
  }
  b_in2_size[0] = in1_size;
  if (in3_size[1] == 1) {
    c_loop_ub = in2_size[1];
  } else {
    c_loop_ub = in3_size[1];
  }
  b_in2_size[1] = c_loop_ub;
  stride_0_0 = (in2_size[0] != 1);
  stride_0_1 = (in2_size[1] != 1);
  stride_1_0 = (in3_size[0] != 1);
  stride_1_1 = (in3_size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < c_loop_ub; i++) {
    for (i1 = 0; i1 < in1_size; i1++) {
      b_in2_data[i1 + in1_size * i] =
          in2_data[i1 * stride_0_0 + in2_size[0] * aux_0_1] -
          in3_data[i1 * stride_1_0 + in3_size[0] * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  in1_size = loop_ub * b_loop_ub;
  return mldivide(b_in2_data, b_in2_size, in4_data,
                  (*(int(*)[1]) & in1_size)[0], in1_data);
}

/*
 * Laub  (schur vera(frozen time sdre))
 *
 * Arguments    : double R
 *                const double Q[4]
 *                const double B[2]
 *                const double A[4]
 *                double K[2]
 * Return Type  : void
 */
void SchurLaub(double R, const double Q[4], const double B[2],
               const double A[4], double K[2])
{
  double b_tmp_data[64];
  double tmp_data[64];
  double T[16];
  double U[16];
  double b_A[16];
  double a__1_data[8];
  double c_tmp_data[8];
  double b_B[4];
  double b_U[4];
  double tr1;
  double tr2;
  int T_size[2];
  int i5;
  int i6;
  int it;
  int k;
  bool exitg1;
  tr1 = -(B[0] / R);
  tr2 = -(B[1] / R);
  b_A[0] = A[0];
  b_A[8] = tr1 * B[0];
  b_A[2] = -Q[0];
  b_A[10] = -A[0];
  b_A[1] = A[1];
  b_A[9] = tr2 * B[0];
  b_A[3] = -Q[1];
  b_A[11] = -A[2];
  b_A[4] = A[2];
  b_A[12] = tr1 * B[1];
  b_A[6] = -Q[2];
  b_A[14] = -A[1];
  b_A[5] = A[3];
  b_A[13] = tr2 * B[1];
  b_A[7] = -Q[3];
  b_A[15] = -A[3];
  schur(b_A, U, T);
  it = 0;
  exitg1 = false;
  while ((!exitg1) && (it < 4)) {
    int i;
    bool changed;
    bool exitg2;
    changed = false;
    i = 1;
    exitg2 = false;
    while ((!exitg2) && (i < 4)) {
      int p;
      int varargin_2_idx_0;
      /*  dimensione del blocco corrente (1x1 o 2x2) */
      if (T[i + ((i - 1) << 2)] != 0.0) {
        p = 2;
      } else {
        p = 1;
      }
      varargin_2_idx_0 = i + p;
      if (varargin_2_idx_0 > 4) {
        exitg2 = true;
      } else {
        int q;
        int tr1_tmp;
        /*  dimensione del blocco successivo */
        if ((varargin_2_idx_0 < 4) &&
            (T[varargin_2_idx_0 + ((varargin_2_idx_0 - 1) << 2)] != 0.0)) {
          q = 2;
        } else {
          q = 1;
        }
        /*  parte reale media degli autovalori dei due blocchi */
        tr1 = 0.0;
        for (k = 0; k < p; k++) {
          tr1_tmp = i + k;
          tr1 += T[(tr1_tmp + ((tr1_tmp - 1) << 2)) - 1];
        }
        tr2 = 0.0;
        for (k = 0; k < q; k++) {
          tr1_tmp = (varargin_2_idx_0 + k) - 1;
          tr2 += T[tr1_tmp + (tr1_tmp << 2)];
        }
        if ((!(tr1 / (double)p < 0.0)) && (tr2 / (double)q < 0.0)) {
          double b_T_data[24];
          double T_data[16];
          int b_tmp_size[2];
          int c_tmp_size[2];
          int tmp_size[2];
          int T_data_tmp;
          int b;
          int b_i;
          int b_loop_ub;
          int i1;
          int i2;
          int i3;
          int i4;
          int loop_ub;
          int r_size_idx_1;
          signed char e_tmp_data[6];
          signed char f_tmp_data[6];
          signed char r_data[6];
          /*  blocco instabile seguito da blocco stabile: scambio (Bai-Demmel)
           */
          b = (varargin_2_idx_0 + q) - 1;
          if (b < i) {
            r_size_idx_1 = 0;
          } else {
            tr1_tmp = b - i;
            r_size_idx_1 = tr1_tmp + 1;
            for (k = 0; k <= tr1_tmp; k++) {
              r_data[k] = (signed char)(i + k);
            }
          }
          if (i > varargin_2_idx_0 - 1) {
            T_data_tmp = 0;
            tr1_tmp = 0;
            loop_ub = 0;
          } else {
            T_data_tmp = i - 1;
            tr1_tmp = varargin_2_idx_0 - 1;
            loop_ub = i - 1;
          }
          if (varargin_2_idx_0 > b) {
            b_i = 0;
            i1 = 0;
            b_loop_ub = 0;
          } else {
            b_i = varargin_2_idx_0 - 1;
            i1 = varargin_2_idx_0 - 1;
            b_loop_ub = b;
          }
          if (i > varargin_2_idx_0 - 1) {
            i2 = 0;
            i3 = 0;
          } else {
            i2 = i - 1;
            i3 = varargin_2_idx_0 - 1;
          }
          if (varargin_2_idx_0 > b) {
            i4 = 0;
            varargin_2_idx_0 = 0;
          } else {
            i4 = varargin_2_idx_0 - 1;
            varargin_2_idx_0 = b;
          }
          /*  T11*X - X*T22 = T12 */
          tr1_tmp -= T_data_tmp;
          T_size[0] = tr1_tmp;
          T_size[1] = tr1_tmp;
          for (k = 0; k < tr1_tmp; k++) {
            for (i5 = 0; i5 < tr1_tmp; i5++) {
              T_data[i5 + tr1_tmp * k] =
                  T[(T_data_tmp + i5) + ((loop_ub + k) << 2)];
            }
          }
          eye(q, b_B, tmp_size);
          kron(b_B, tmp_size, T_data, T_size, tmp_data, b_tmp_size);
          tr1_tmp = b_loop_ub - i1;
          T_size[0] = tr1_tmp;
          T_size[1] = tr1_tmp;
          for (k = 0; k < tr1_tmp; k++) {
            for (i6 = 0; i6 < tr1_tmp; i6++) {
              T_data[i6 + tr1_tmp * k] = T[(b_i + k) + ((i1 + i6) << 2)];
            }
          }
          eye(p, b_B, c_tmp_size);
          kron(T_data, T_size, b_B, c_tmp_size, b_tmp_data, tmp_size);
          if ((b_tmp_size[0] == tmp_size[0]) &&
              (b_tmp_size[1] == tmp_size[1])) {
            double d_tmp_data[64];
            b_loop_ub = i3 - i2;
            loop_ub = varargin_2_idx_0 - i4;
            for (k = 0; k < loop_ub; k++) {
              for (i6 = 0; i6 < b_loop_ub; i6++) {
                T_data[i6 + b_loop_ub * k] = T[(i2 + i6) + ((i4 + k) << 2)];
              }
            }
            tr1_tmp = b_tmp_size[0] * b_tmp_size[1];
            for (k = 0; k < tr1_tmp; k++) {
              d_tmp_data[k] = tmp_data[k] - b_tmp_data[k];
            }
            tr1_tmp = b_loop_ub * loop_ub;
            mldivide(d_tmp_data, b_tmp_size, T_data,
                     (*(int(*)[1]) & tr1_tmp)[0], c_tmp_data);
          } else {
            binary_expand_op(c_tmp_data, tmp_data, b_tmp_size, b_tmp_data,
                             tmp_size, T, i2, i3, i4, varargin_2_idx_0);
          }
          tr1_tmp = p * q;
          for (k = 0; k < tr1_tmp; k++) {
            b_B[k] = -c_tmp_data[k];
          }
          eye(q, b_U, tmp_size);
          varargin_2_idx_0 = tmp_size[0];
          tmp_size[0] += p;
          tmp_size[1] = q;
          for (k = 0; k < q; k++) {
            for (i6 = 0; i6 < p; i6++) {
              c_tmp_data[i6 + tmp_size[0] * k] = b_B[i6 + p * k];
            }
          }
          for (k = 0; k < q; k++) {
            for (i6 = 0; i6 < varargin_2_idx_0; i6++) {
              c_tmp_data[(i6 + p) + tmp_size[0] * k] =
                  b_U[i6 + varargin_2_idx_0 * k];
            }
          }
          qr(c_tmp_data, tmp_size, T_data, T_size, a__1_data, c_tmp_size);
          for (k = 0; k < r_size_idx_1; k++) {
            tr1_tmp = r_data[k];
            e_tmp_data[k] = (signed char)(tr1_tmp - 1);
            f_tmp_data[k] = (signed char)tr1_tmp;
            tr1_tmp = (tr1_tmp - 1) << 2;
            b_T_data[4 * k] = T[tr1_tmp];
            b_T_data[4 * k + 1] = T[tr1_tmp + 1];
            b_T_data[4 * k + 2] = T[tr1_tmp + 2];
            b_T_data[4 * k + 3] = T[tr1_tmp + 3];
          }
          varargin_2_idx_0 = T_size[1];
          for (k = 0; k < varargin_2_idx_0; k++) {
            b_A[4 * k] = 0.0;
            tr1_tmp = 4 * k + 1;
            b_A[tr1_tmp] = 0.0;
            loop_ub = 4 * k + 2;
            b_A[loop_ub] = 0.0;
            b_loop_ub = 4 * k + 3;
            b_A[b_loop_ub] = 0.0;
            for (i6 = 0; i6 < r_size_idx_1; i6++) {
              tr1 = T_data[i6 + T_size[0] * k];
              b_A[4 * k] += b_T_data[4 * i6] * tr1;
              b_A[tr1_tmp] += b_T_data[4 * i6 + 1] * tr1;
              b_A[loop_ub] += b_T_data[4 * i6 + 2] * tr1;
              b_A[b_loop_ub] += b_T_data[4 * i6 + 3] * tr1;
            }
          }
          for (k = 0; k < r_size_idx_1; k++) {
            tr1_tmp = e_tmp_data[k] << 2;
            T[tr1_tmp] = b_A[4 * k];
            T[tr1_tmp + 1] = b_A[4 * k + 1];
            T[tr1_tmp + 2] = b_A[4 * k + 2];
            T[tr1_tmp + 3] = b_A[4 * k + 3];
            e_tmp_data[k] = (signed char)(f_tmp_data[k] - 1);
          }
          tr1_tmp = T_size[0];
          loop_ub = T_size[1];
          for (i5 = 0; i5 < 4; i5++) {
            for (k = 0; k < r_size_idx_1; k++) {
              b_T_data[k + r_size_idx_1 * i5] =
                  T[(f_tmp_data[k] + (i5 << 2)) - 1];
            }
            for (k = 0; k < varargin_2_idx_0; k++) {
              tr1 = 0.0;
              for (i6 = 0; i6 < tr1_tmp; i6++) {
                tr1 += T_data[i6 + T_size[0] * k] *
                       b_T_data[i6 + r_size_idx_1 * i5];
              }
              b_A[k + loop_ub * i5] = tr1;
            }
          }
          for (k = 0; k < 4; k++) {
            for (i6 = 0; i6 < r_size_idx_1; i6++) {
              T[e_tmp_data[i6] + (k << 2)] = b_A[i6 + loop_ub * k];
            }
          }
          for (k = 0; k < r_size_idx_1; k++) {
            tr1_tmp = (f_tmp_data[k] - 1) << 2;
            b_T_data[4 * k] = U[tr1_tmp];
            b_T_data[4 * k + 1] = U[tr1_tmp + 1];
            b_T_data[4 * k + 2] = U[tr1_tmp + 2];
            b_T_data[4 * k + 3] = U[tr1_tmp + 3];
          }
          for (k = 0; k < varargin_2_idx_0; k++) {
            b_A[4 * k] = 0.0;
            tr1_tmp = 4 * k + 1;
            b_A[tr1_tmp] = 0.0;
            T_data_tmp = 4 * k + 2;
            b_A[T_data_tmp] = 0.0;
            loop_ub = 4 * k + 3;
            b_A[loop_ub] = 0.0;
            for (i6 = 0; i6 < r_size_idx_1; i6++) {
              tr1 = T_data[i6 + T_size[0] * k];
              b_A[4 * k] += b_T_data[4 * i6] * tr1;
              b_A[tr1_tmp] += b_T_data[4 * i6 + 1] * tr1;
              b_A[T_data_tmp] += b_T_data[4 * i6 + 2] * tr1;
              b_A[loop_ub] += b_T_data[4 * i6 + 3] * tr1;
            }
          }
          for (k = 0; k < r_size_idx_1; k++) {
            tr1_tmp = e_tmp_data[k] << 2;
            U[tr1_tmp] = b_A[4 * k];
            U[tr1_tmp + 1] = b_A[4 * k + 1];
            U[tr1_tmp + 2] = b_A[4 * k + 2];
            U[tr1_tmp + 3] = b_A[4 * k + 3];
          }
          b_loop_ub = i + q;
          if (b_loop_ub > b) {
            T_data_tmp = 0;
            b = 0;
          } else {
            T_data_tmp = b_loop_ub - 1;
          }
          if (i > b_loop_ub - 1) {
            loop_ub = 0;
            tr1_tmp = 0;
          } else {
            loop_ub = i - 1;
            tr1_tmp = b_loop_ub - 1;
          }
          varargin_2_idx_0 = b - T_data_tmp;
          tr1_tmp -= loop_ub;
          for (k = 0; k < tr1_tmp; k++) {
            if (varargin_2_idx_0 - 1 >= 0) {
              memset(&T[k * 4 + (T_data_tmp + loop_ub * 4)], 0,
                     (unsigned int)((((varargin_2_idx_0 + T_data_tmp) +
                                      loop_ub * 4) -
                                     T_data_tmp) -
                                    loop_ub * 4) *
                         sizeof(double));
            }
          }
          changed = true;
          i = b_loop_ub;
          /*  il blocco in posizione i ora ha dimensione q */
        } else {
          i = varargin_2_idx_0;
        }
      }
    }
    if (!changed) {
      exitg1 = true;
    } else {
      it++;
    }
  }
  double P[4];
  b_B[0] = U[2];
  b_U[0] = U[0];
  b_B[1] = U[3];
  b_U[1] = U[1];
  b_B[2] = U[6];
  b_U[2] = U[4];
  b_B[3] = U[7];
  b_U[3] = U[5];
  mrdiv(b_B, b_U, P);
  b_B[0] = (P[0] + P[0]) / 2.0;
  tr1 = (P[1] + P[2]) / 2.0;
  b_B[3] = (P[3] + P[3]) / 2.0;
  K[0] = -((B[0] * b_B[0] + B[1] * tr1) / R);
  K[1] = -((B[0] * tr1 + B[1] * b_B[3]) / R);
}

/*
 * File trailer for SchurLaub.c
 *
 * [EOF]
 */
