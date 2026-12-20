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
void car_err_fun(double *nom_x, double *delta_x, double *out_286508607769975762);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7603675039423820126);
void car_H_mod_fun(double *state, double *out_4875702856449876995);
void car_f_fun(double *state, double dt, double *out_6052985002402774347);
void car_F_fun(double *state, double dt, double *out_6638564246471356200);
void car_h_25(double *state, double *unused, double *out_6883991433463389442);
void car_H_25(double *state, double *unused, double *out_1352722206460385318);
void car_h_24(double *state, double *unused, double *out_4409335500486871336);
void car_H_24(double *state, double *unused, double *out_4458663424562391647);
void car_h_30(double *state, double *unused, double *out_4791917413895811238);
void car_H_30(double *state, double *unused, double *out_5563968135031231437);
void car_h_26(double *state, double *unused, double *out_5461821407006643677);
void car_H_26(double *state, double *unused, double *out_5094225525334441542);
void car_h_27(double *state, double *unused, double *out_2486039352181760430);
void car_H_27(double *state, double *unused, double *out_3656824465404050299);
void car_h_29(double *state, double *unused, double *out_734587520826630032);
void car_H_29(double *state, double *unused, double *out_5370187192273601332);
void car_h_28(double *state, double *unused, double *out_3429549205083422865);
void car_H_28(double *state, double *unused, double *out_3406556920708275081);
void car_h_31(double *state, double *unused, double *out_6726804765112260297);
void car_H_31(double *state, double *unused, double *out_1322076244583424890);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}