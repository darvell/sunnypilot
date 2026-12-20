#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_6719653574388423776);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3605887166887383459);
void car_H_mod_fun(double *state, double *out_2627401028522944133);
void car_f_fun(double *state, double dt, double *out_1434377661817589459);
void car_F_fun(double *state, double dt, double *out_7379161390807461597);
void car_h_25(double *state, double *unused, double *out_7109873958188581060);
void car_H_25(double *state, double *unused, double *out_3931740138714915753);
void car_h_24(double *state, double *unused, double *out_7784014476785478110);
void car_H_24(double *state, double *unused, double *out_6104389737720415319);
void car_h_30(double *state, double *unused, double *out_339038731838230124);
void car_H_30(double *state, double *unused, double *out_2984950202776701002);
void car_h_26(double *state, double *unused, double *out_264277152838247393);
void car_H_26(double *state, double *unused, double *out_7673243457588971977);
void car_h_27(double *state, double *unused, double *out_6335196847860124911);
void car_H_27(double *state, double *unused, double *out_6235842397658580734);
void car_h_29(double *state, double *unused, double *out_1020588799171139704);
void car_H_29(double *state, double *unused, double *out_903175835893274942);
void car_h_28(double *state, double *unused, double *out_7278706700761787346);
void car_H_28(double *state, double *unused, double *out_5985574852962805516);
void car_h_31(double *state, double *unused, double *out_7267060626539710205);
void car_H_31(double *state, double *unused, double *out_3901094176837955325);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}