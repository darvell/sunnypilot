#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3168741585565747426);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8279944419434993053);
void pose_H_mod_fun(double *state, double *out_7095110269361907353);
void pose_f_fun(double *state, double dt, double *out_8790411650291825251);
void pose_F_fun(double *state, double dt, double *out_8199992595643310967);
void pose_h_4(double *state, double *unused, double *out_167130695084103136);
void pose_H_4(double *state, double *unused, double *out_4423111124656923457);
void pose_h_10(double *state, double *unused, double *out_5672710275386582606);
void pose_H_10(double *state, double *unused, double *out_3306925613797366740);
void pose_h_13(double *state, double *unused, double *out_758489605473032371);
void pose_H_13(double *state, double *unused, double *out_1210837299324590656);
void pose_h_14(double *state, double *unused, double *out_1436265945557377510);
void pose_H_14(double *state, double *unused, double *out_459870268317438928);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}