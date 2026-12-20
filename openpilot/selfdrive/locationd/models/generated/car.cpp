#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_286508607769975762) {
   out_286508607769975762[0] = delta_x[0] + nom_x[0];
   out_286508607769975762[1] = delta_x[1] + nom_x[1];
   out_286508607769975762[2] = delta_x[2] + nom_x[2];
   out_286508607769975762[3] = delta_x[3] + nom_x[3];
   out_286508607769975762[4] = delta_x[4] + nom_x[4];
   out_286508607769975762[5] = delta_x[5] + nom_x[5];
   out_286508607769975762[6] = delta_x[6] + nom_x[6];
   out_286508607769975762[7] = delta_x[7] + nom_x[7];
   out_286508607769975762[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7603675039423820126) {
   out_7603675039423820126[0] = -nom_x[0] + true_x[0];
   out_7603675039423820126[1] = -nom_x[1] + true_x[1];
   out_7603675039423820126[2] = -nom_x[2] + true_x[2];
   out_7603675039423820126[3] = -nom_x[3] + true_x[3];
   out_7603675039423820126[4] = -nom_x[4] + true_x[4];
   out_7603675039423820126[5] = -nom_x[5] + true_x[5];
   out_7603675039423820126[6] = -nom_x[6] + true_x[6];
   out_7603675039423820126[7] = -nom_x[7] + true_x[7];
   out_7603675039423820126[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4875702856449876995) {
   out_4875702856449876995[0] = 1.0;
   out_4875702856449876995[1] = 0.0;
   out_4875702856449876995[2] = 0.0;
   out_4875702856449876995[3] = 0.0;
   out_4875702856449876995[4] = 0.0;
   out_4875702856449876995[5] = 0.0;
   out_4875702856449876995[6] = 0.0;
   out_4875702856449876995[7] = 0.0;
   out_4875702856449876995[8] = 0.0;
   out_4875702856449876995[9] = 0.0;
   out_4875702856449876995[10] = 1.0;
   out_4875702856449876995[11] = 0.0;
   out_4875702856449876995[12] = 0.0;
   out_4875702856449876995[13] = 0.0;
   out_4875702856449876995[14] = 0.0;
   out_4875702856449876995[15] = 0.0;
   out_4875702856449876995[16] = 0.0;
   out_4875702856449876995[17] = 0.0;
   out_4875702856449876995[18] = 0.0;
   out_4875702856449876995[19] = 0.0;
   out_4875702856449876995[20] = 1.0;
   out_4875702856449876995[21] = 0.0;
   out_4875702856449876995[22] = 0.0;
   out_4875702856449876995[23] = 0.0;
   out_4875702856449876995[24] = 0.0;
   out_4875702856449876995[25] = 0.0;
   out_4875702856449876995[26] = 0.0;
   out_4875702856449876995[27] = 0.0;
   out_4875702856449876995[28] = 0.0;
   out_4875702856449876995[29] = 0.0;
   out_4875702856449876995[30] = 1.0;
   out_4875702856449876995[31] = 0.0;
   out_4875702856449876995[32] = 0.0;
   out_4875702856449876995[33] = 0.0;
   out_4875702856449876995[34] = 0.0;
   out_4875702856449876995[35] = 0.0;
   out_4875702856449876995[36] = 0.0;
   out_4875702856449876995[37] = 0.0;
   out_4875702856449876995[38] = 0.0;
   out_4875702856449876995[39] = 0.0;
   out_4875702856449876995[40] = 1.0;
   out_4875702856449876995[41] = 0.0;
   out_4875702856449876995[42] = 0.0;
   out_4875702856449876995[43] = 0.0;
   out_4875702856449876995[44] = 0.0;
   out_4875702856449876995[45] = 0.0;
   out_4875702856449876995[46] = 0.0;
   out_4875702856449876995[47] = 0.0;
   out_4875702856449876995[48] = 0.0;
   out_4875702856449876995[49] = 0.0;
   out_4875702856449876995[50] = 1.0;
   out_4875702856449876995[51] = 0.0;
   out_4875702856449876995[52] = 0.0;
   out_4875702856449876995[53] = 0.0;
   out_4875702856449876995[54] = 0.0;
   out_4875702856449876995[55] = 0.0;
   out_4875702856449876995[56] = 0.0;
   out_4875702856449876995[57] = 0.0;
   out_4875702856449876995[58] = 0.0;
   out_4875702856449876995[59] = 0.0;
   out_4875702856449876995[60] = 1.0;
   out_4875702856449876995[61] = 0.0;
   out_4875702856449876995[62] = 0.0;
   out_4875702856449876995[63] = 0.0;
   out_4875702856449876995[64] = 0.0;
   out_4875702856449876995[65] = 0.0;
   out_4875702856449876995[66] = 0.0;
   out_4875702856449876995[67] = 0.0;
   out_4875702856449876995[68] = 0.0;
   out_4875702856449876995[69] = 0.0;
   out_4875702856449876995[70] = 1.0;
   out_4875702856449876995[71] = 0.0;
   out_4875702856449876995[72] = 0.0;
   out_4875702856449876995[73] = 0.0;
   out_4875702856449876995[74] = 0.0;
   out_4875702856449876995[75] = 0.0;
   out_4875702856449876995[76] = 0.0;
   out_4875702856449876995[77] = 0.0;
   out_4875702856449876995[78] = 0.0;
   out_4875702856449876995[79] = 0.0;
   out_4875702856449876995[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6052985002402774347) {
   out_6052985002402774347[0] = state[0];
   out_6052985002402774347[1] = state[1];
   out_6052985002402774347[2] = state[2];
   out_6052985002402774347[3] = state[3];
   out_6052985002402774347[4] = state[4];
   out_6052985002402774347[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6052985002402774347[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6052985002402774347[7] = state[7];
   out_6052985002402774347[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6638564246471356200) {
   out_6638564246471356200[0] = 1;
   out_6638564246471356200[1] = 0;
   out_6638564246471356200[2] = 0;
   out_6638564246471356200[3] = 0;
   out_6638564246471356200[4] = 0;
   out_6638564246471356200[5] = 0;
   out_6638564246471356200[6] = 0;
   out_6638564246471356200[7] = 0;
   out_6638564246471356200[8] = 0;
   out_6638564246471356200[9] = 0;
   out_6638564246471356200[10] = 1;
   out_6638564246471356200[11] = 0;
   out_6638564246471356200[12] = 0;
   out_6638564246471356200[13] = 0;
   out_6638564246471356200[14] = 0;
   out_6638564246471356200[15] = 0;
   out_6638564246471356200[16] = 0;
   out_6638564246471356200[17] = 0;
   out_6638564246471356200[18] = 0;
   out_6638564246471356200[19] = 0;
   out_6638564246471356200[20] = 1;
   out_6638564246471356200[21] = 0;
   out_6638564246471356200[22] = 0;
   out_6638564246471356200[23] = 0;
   out_6638564246471356200[24] = 0;
   out_6638564246471356200[25] = 0;
   out_6638564246471356200[26] = 0;
   out_6638564246471356200[27] = 0;
   out_6638564246471356200[28] = 0;
   out_6638564246471356200[29] = 0;
   out_6638564246471356200[30] = 1;
   out_6638564246471356200[31] = 0;
   out_6638564246471356200[32] = 0;
   out_6638564246471356200[33] = 0;
   out_6638564246471356200[34] = 0;
   out_6638564246471356200[35] = 0;
   out_6638564246471356200[36] = 0;
   out_6638564246471356200[37] = 0;
   out_6638564246471356200[38] = 0;
   out_6638564246471356200[39] = 0;
   out_6638564246471356200[40] = 1;
   out_6638564246471356200[41] = 0;
   out_6638564246471356200[42] = 0;
   out_6638564246471356200[43] = 0;
   out_6638564246471356200[44] = 0;
   out_6638564246471356200[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6638564246471356200[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6638564246471356200[47] = -dt*stiffness_front*state[0]/state[1];
   out_6638564246471356200[48] = -dt*stiffness_front*state[0]/state[1];
   out_6638564246471356200[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6638564246471356200[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6638564246471356200[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6638564246471356200[52] = dt*stiffness_front*state[0]/state[1];
   out_6638564246471356200[53] = -9.8100000000000005*dt;
   out_6638564246471356200[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6638564246471356200[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6638564246471356200[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6638564246471356200[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6638564246471356200[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6638564246471356200[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6638564246471356200[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6638564246471356200[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6638564246471356200[62] = 0;
   out_6638564246471356200[63] = 0;
   out_6638564246471356200[64] = 0;
   out_6638564246471356200[65] = 0;
   out_6638564246471356200[66] = 0;
   out_6638564246471356200[67] = 0;
   out_6638564246471356200[68] = 0;
   out_6638564246471356200[69] = 0;
   out_6638564246471356200[70] = 1;
   out_6638564246471356200[71] = 0;
   out_6638564246471356200[72] = 0;
   out_6638564246471356200[73] = 0;
   out_6638564246471356200[74] = 0;
   out_6638564246471356200[75] = 0;
   out_6638564246471356200[76] = 0;
   out_6638564246471356200[77] = 0;
   out_6638564246471356200[78] = 0;
   out_6638564246471356200[79] = 0;
   out_6638564246471356200[80] = 1;
}
void h_25(double *state, double *unused, double *out_6883991433463389442) {
   out_6883991433463389442[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1352722206460385318) {
   out_1352722206460385318[0] = 0;
   out_1352722206460385318[1] = 0;
   out_1352722206460385318[2] = 0;
   out_1352722206460385318[3] = 0;
   out_1352722206460385318[4] = 0;
   out_1352722206460385318[5] = 0;
   out_1352722206460385318[6] = 1;
   out_1352722206460385318[7] = 0;
   out_1352722206460385318[8] = 0;
}
void h_24(double *state, double *unused, double *out_4409335500486871336) {
   out_4409335500486871336[0] = state[4];
   out_4409335500486871336[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4458663424562391647) {
   out_4458663424562391647[0] = 0;
   out_4458663424562391647[1] = 0;
   out_4458663424562391647[2] = 0;
   out_4458663424562391647[3] = 0;
   out_4458663424562391647[4] = 1;
   out_4458663424562391647[5] = 0;
   out_4458663424562391647[6] = 0;
   out_4458663424562391647[7] = 0;
   out_4458663424562391647[8] = 0;
   out_4458663424562391647[9] = 0;
   out_4458663424562391647[10] = 0;
   out_4458663424562391647[11] = 0;
   out_4458663424562391647[12] = 0;
   out_4458663424562391647[13] = 0;
   out_4458663424562391647[14] = 1;
   out_4458663424562391647[15] = 0;
   out_4458663424562391647[16] = 0;
   out_4458663424562391647[17] = 0;
}
void h_30(double *state, double *unused, double *out_4791917413895811238) {
   out_4791917413895811238[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5563968135031231437) {
   out_5563968135031231437[0] = 0;
   out_5563968135031231437[1] = 0;
   out_5563968135031231437[2] = 0;
   out_5563968135031231437[3] = 0;
   out_5563968135031231437[4] = 1;
   out_5563968135031231437[5] = 0;
   out_5563968135031231437[6] = 0;
   out_5563968135031231437[7] = 0;
   out_5563968135031231437[8] = 0;
}
void h_26(double *state, double *unused, double *out_5461821407006643677) {
   out_5461821407006643677[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5094225525334441542) {
   out_5094225525334441542[0] = 0;
   out_5094225525334441542[1] = 0;
   out_5094225525334441542[2] = 0;
   out_5094225525334441542[3] = 0;
   out_5094225525334441542[4] = 0;
   out_5094225525334441542[5] = 0;
   out_5094225525334441542[6] = 0;
   out_5094225525334441542[7] = 1;
   out_5094225525334441542[8] = 0;
}
void h_27(double *state, double *unused, double *out_2486039352181760430) {
   out_2486039352181760430[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3656824465404050299) {
   out_3656824465404050299[0] = 0;
   out_3656824465404050299[1] = 0;
   out_3656824465404050299[2] = 0;
   out_3656824465404050299[3] = 1;
   out_3656824465404050299[4] = 0;
   out_3656824465404050299[5] = 0;
   out_3656824465404050299[6] = 0;
   out_3656824465404050299[7] = 0;
   out_3656824465404050299[8] = 0;
}
void h_29(double *state, double *unused, double *out_734587520826630032) {
   out_734587520826630032[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5370187192273601332) {
   out_5370187192273601332[0] = 0;
   out_5370187192273601332[1] = 1;
   out_5370187192273601332[2] = 0;
   out_5370187192273601332[3] = 0;
   out_5370187192273601332[4] = 0;
   out_5370187192273601332[5] = 0;
   out_5370187192273601332[6] = 0;
   out_5370187192273601332[7] = 0;
   out_5370187192273601332[8] = 0;
}
void h_28(double *state, double *unused, double *out_3429549205083422865) {
   out_3429549205083422865[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3406556920708275081) {
   out_3406556920708275081[0] = 1;
   out_3406556920708275081[1] = 0;
   out_3406556920708275081[2] = 0;
   out_3406556920708275081[3] = 0;
   out_3406556920708275081[4] = 0;
   out_3406556920708275081[5] = 0;
   out_3406556920708275081[6] = 0;
   out_3406556920708275081[7] = 0;
   out_3406556920708275081[8] = 0;
}
void h_31(double *state, double *unused, double *out_6726804765112260297) {
   out_6726804765112260297[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1322076244583424890) {
   out_1322076244583424890[0] = 0;
   out_1322076244583424890[1] = 0;
   out_1322076244583424890[2] = 0;
   out_1322076244583424890[3] = 0;
   out_1322076244583424890[4] = 0;
   out_1322076244583424890[5] = 0;
   out_1322076244583424890[6] = 0;
   out_1322076244583424890[7] = 0;
   out_1322076244583424890[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_286508607769975762) {
  err_fun(nom_x, delta_x, out_286508607769975762);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7603675039423820126) {
  inv_err_fun(nom_x, true_x, out_7603675039423820126);
}
void car_H_mod_fun(double *state, double *out_4875702856449876995) {
  H_mod_fun(state, out_4875702856449876995);
}
void car_f_fun(double *state, double dt, double *out_6052985002402774347) {
  f_fun(state,  dt, out_6052985002402774347);
}
void car_F_fun(double *state, double dt, double *out_6638564246471356200) {
  F_fun(state,  dt, out_6638564246471356200);
}
void car_h_25(double *state, double *unused, double *out_6883991433463389442) {
  h_25(state, unused, out_6883991433463389442);
}
void car_H_25(double *state, double *unused, double *out_1352722206460385318) {
  H_25(state, unused, out_1352722206460385318);
}
void car_h_24(double *state, double *unused, double *out_4409335500486871336) {
  h_24(state, unused, out_4409335500486871336);
}
void car_H_24(double *state, double *unused, double *out_4458663424562391647) {
  H_24(state, unused, out_4458663424562391647);
}
void car_h_30(double *state, double *unused, double *out_4791917413895811238) {
  h_30(state, unused, out_4791917413895811238);
}
void car_H_30(double *state, double *unused, double *out_5563968135031231437) {
  H_30(state, unused, out_5563968135031231437);
}
void car_h_26(double *state, double *unused, double *out_5461821407006643677) {
  h_26(state, unused, out_5461821407006643677);
}
void car_H_26(double *state, double *unused, double *out_5094225525334441542) {
  H_26(state, unused, out_5094225525334441542);
}
void car_h_27(double *state, double *unused, double *out_2486039352181760430) {
  h_27(state, unused, out_2486039352181760430);
}
void car_H_27(double *state, double *unused, double *out_3656824465404050299) {
  H_27(state, unused, out_3656824465404050299);
}
void car_h_29(double *state, double *unused, double *out_734587520826630032) {
  h_29(state, unused, out_734587520826630032);
}
void car_H_29(double *state, double *unused, double *out_5370187192273601332) {
  H_29(state, unused, out_5370187192273601332);
}
void car_h_28(double *state, double *unused, double *out_3429549205083422865) {
  h_28(state, unused, out_3429549205083422865);
}
void car_H_28(double *state, double *unused, double *out_3406556920708275081) {
  H_28(state, unused, out_3406556920708275081);
}
void car_h_31(double *state, double *unused, double *out_6726804765112260297) {
  h_31(state, unused, out_6726804765112260297);
}
void car_H_31(double *state, double *unused, double *out_1322076244583424890) {
  H_31(state, unused, out_1322076244583424890);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
