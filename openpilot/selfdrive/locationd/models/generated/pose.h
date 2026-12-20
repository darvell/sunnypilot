#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2669207855217963479);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7503025330763723645);
void pose_H_mod_fun(double *state, double *out_7009752067199401582);
void pose_f_fun(double *state, double dt, double *out_2090329897239419951);
void pose_F_fun(double *state, double dt, double *out_7476132759330390913);
void pose_h_4(double *state, double *unused, double *out_3230001926833584148);
void pose_H_4(double *state, double *unused, double *out_8906826709803797356);
void pose_h_10(double *state, double *unused, double *out_7713237052809688563);
void pose_H_10(double *state, double *unused, double *out_4207587204496055821);
void pose_h_13(double *state, double *unused, double *out_8044796475898841184);
void pose_H_13(double *state, double *unused, double *out_5694552884471464555);
void pose_h_14(double *state, double *unused, double *out_1765240913293509290);
void pose_H_14(double *state, double *unused, double *out_4943585853464312827);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}