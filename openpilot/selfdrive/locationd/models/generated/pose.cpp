#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3168741585565747426) {
   out_3168741585565747426[0] = delta_x[0] + nom_x[0];
   out_3168741585565747426[1] = delta_x[1] + nom_x[1];
   out_3168741585565747426[2] = delta_x[2] + nom_x[2];
   out_3168741585565747426[3] = delta_x[3] + nom_x[3];
   out_3168741585565747426[4] = delta_x[4] + nom_x[4];
   out_3168741585565747426[5] = delta_x[5] + nom_x[5];
   out_3168741585565747426[6] = delta_x[6] + nom_x[6];
   out_3168741585565747426[7] = delta_x[7] + nom_x[7];
   out_3168741585565747426[8] = delta_x[8] + nom_x[8];
   out_3168741585565747426[9] = delta_x[9] + nom_x[9];
   out_3168741585565747426[10] = delta_x[10] + nom_x[10];
   out_3168741585565747426[11] = delta_x[11] + nom_x[11];
   out_3168741585565747426[12] = delta_x[12] + nom_x[12];
   out_3168741585565747426[13] = delta_x[13] + nom_x[13];
   out_3168741585565747426[14] = delta_x[14] + nom_x[14];
   out_3168741585565747426[15] = delta_x[15] + nom_x[15];
   out_3168741585565747426[16] = delta_x[16] + nom_x[16];
   out_3168741585565747426[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8279944419434993053) {
   out_8279944419434993053[0] = -nom_x[0] + true_x[0];
   out_8279944419434993053[1] = -nom_x[1] + true_x[1];
   out_8279944419434993053[2] = -nom_x[2] + true_x[2];
   out_8279944419434993053[3] = -nom_x[3] + true_x[3];
   out_8279944419434993053[4] = -nom_x[4] + true_x[4];
   out_8279944419434993053[5] = -nom_x[5] + true_x[5];
   out_8279944419434993053[6] = -nom_x[6] + true_x[6];
   out_8279944419434993053[7] = -nom_x[7] + true_x[7];
   out_8279944419434993053[8] = -nom_x[8] + true_x[8];
   out_8279944419434993053[9] = -nom_x[9] + true_x[9];
   out_8279944419434993053[10] = -nom_x[10] + true_x[10];
   out_8279944419434993053[11] = -nom_x[11] + true_x[11];
   out_8279944419434993053[12] = -nom_x[12] + true_x[12];
   out_8279944419434993053[13] = -nom_x[13] + true_x[13];
   out_8279944419434993053[14] = -nom_x[14] + true_x[14];
   out_8279944419434993053[15] = -nom_x[15] + true_x[15];
   out_8279944419434993053[16] = -nom_x[16] + true_x[16];
   out_8279944419434993053[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7095110269361907353) {
   out_7095110269361907353[0] = 1.0;
   out_7095110269361907353[1] = 0.0;
   out_7095110269361907353[2] = 0.0;
   out_7095110269361907353[3] = 0.0;
   out_7095110269361907353[4] = 0.0;
   out_7095110269361907353[5] = 0.0;
   out_7095110269361907353[6] = 0.0;
   out_7095110269361907353[7] = 0.0;
   out_7095110269361907353[8] = 0.0;
   out_7095110269361907353[9] = 0.0;
   out_7095110269361907353[10] = 0.0;
   out_7095110269361907353[11] = 0.0;
   out_7095110269361907353[12] = 0.0;
   out_7095110269361907353[13] = 0.0;
   out_7095110269361907353[14] = 0.0;
   out_7095110269361907353[15] = 0.0;
   out_7095110269361907353[16] = 0.0;
   out_7095110269361907353[17] = 0.0;
   out_7095110269361907353[18] = 0.0;
   out_7095110269361907353[19] = 1.0;
   out_7095110269361907353[20] = 0.0;
   out_7095110269361907353[21] = 0.0;
   out_7095110269361907353[22] = 0.0;
   out_7095110269361907353[23] = 0.0;
   out_7095110269361907353[24] = 0.0;
   out_7095110269361907353[25] = 0.0;
   out_7095110269361907353[26] = 0.0;
   out_7095110269361907353[27] = 0.0;
   out_7095110269361907353[28] = 0.0;
   out_7095110269361907353[29] = 0.0;
   out_7095110269361907353[30] = 0.0;
   out_7095110269361907353[31] = 0.0;
   out_7095110269361907353[32] = 0.0;
   out_7095110269361907353[33] = 0.0;
   out_7095110269361907353[34] = 0.0;
   out_7095110269361907353[35] = 0.0;
   out_7095110269361907353[36] = 0.0;
   out_7095110269361907353[37] = 0.0;
   out_7095110269361907353[38] = 1.0;
   out_7095110269361907353[39] = 0.0;
   out_7095110269361907353[40] = 0.0;
   out_7095110269361907353[41] = 0.0;
   out_7095110269361907353[42] = 0.0;
   out_7095110269361907353[43] = 0.0;
   out_7095110269361907353[44] = 0.0;
   out_7095110269361907353[45] = 0.0;
   out_7095110269361907353[46] = 0.0;
   out_7095110269361907353[47] = 0.0;
   out_7095110269361907353[48] = 0.0;
   out_7095110269361907353[49] = 0.0;
   out_7095110269361907353[50] = 0.0;
   out_7095110269361907353[51] = 0.0;
   out_7095110269361907353[52] = 0.0;
   out_7095110269361907353[53] = 0.0;
   out_7095110269361907353[54] = 0.0;
   out_7095110269361907353[55] = 0.0;
   out_7095110269361907353[56] = 0.0;
   out_7095110269361907353[57] = 1.0;
   out_7095110269361907353[58] = 0.0;
   out_7095110269361907353[59] = 0.0;
   out_7095110269361907353[60] = 0.0;
   out_7095110269361907353[61] = 0.0;
   out_7095110269361907353[62] = 0.0;
   out_7095110269361907353[63] = 0.0;
   out_7095110269361907353[64] = 0.0;
   out_7095110269361907353[65] = 0.0;
   out_7095110269361907353[66] = 0.0;
   out_7095110269361907353[67] = 0.0;
   out_7095110269361907353[68] = 0.0;
   out_7095110269361907353[69] = 0.0;
   out_7095110269361907353[70] = 0.0;
   out_7095110269361907353[71] = 0.0;
   out_7095110269361907353[72] = 0.0;
   out_7095110269361907353[73] = 0.0;
   out_7095110269361907353[74] = 0.0;
   out_7095110269361907353[75] = 0.0;
   out_7095110269361907353[76] = 1.0;
   out_7095110269361907353[77] = 0.0;
   out_7095110269361907353[78] = 0.0;
   out_7095110269361907353[79] = 0.0;
   out_7095110269361907353[80] = 0.0;
   out_7095110269361907353[81] = 0.0;
   out_7095110269361907353[82] = 0.0;
   out_7095110269361907353[83] = 0.0;
   out_7095110269361907353[84] = 0.0;
   out_7095110269361907353[85] = 0.0;
   out_7095110269361907353[86] = 0.0;
   out_7095110269361907353[87] = 0.0;
   out_7095110269361907353[88] = 0.0;
   out_7095110269361907353[89] = 0.0;
   out_7095110269361907353[90] = 0.0;
   out_7095110269361907353[91] = 0.0;
   out_7095110269361907353[92] = 0.0;
   out_7095110269361907353[93] = 0.0;
   out_7095110269361907353[94] = 0.0;
   out_7095110269361907353[95] = 1.0;
   out_7095110269361907353[96] = 0.0;
   out_7095110269361907353[97] = 0.0;
   out_7095110269361907353[98] = 0.0;
   out_7095110269361907353[99] = 0.0;
   out_7095110269361907353[100] = 0.0;
   out_7095110269361907353[101] = 0.0;
   out_7095110269361907353[102] = 0.0;
   out_7095110269361907353[103] = 0.0;
   out_7095110269361907353[104] = 0.0;
   out_7095110269361907353[105] = 0.0;
   out_7095110269361907353[106] = 0.0;
   out_7095110269361907353[107] = 0.0;
   out_7095110269361907353[108] = 0.0;
   out_7095110269361907353[109] = 0.0;
   out_7095110269361907353[110] = 0.0;
   out_7095110269361907353[111] = 0.0;
   out_7095110269361907353[112] = 0.0;
   out_7095110269361907353[113] = 0.0;
   out_7095110269361907353[114] = 1.0;
   out_7095110269361907353[115] = 0.0;
   out_7095110269361907353[116] = 0.0;
   out_7095110269361907353[117] = 0.0;
   out_7095110269361907353[118] = 0.0;
   out_7095110269361907353[119] = 0.0;
   out_7095110269361907353[120] = 0.0;
   out_7095110269361907353[121] = 0.0;
   out_7095110269361907353[122] = 0.0;
   out_7095110269361907353[123] = 0.0;
   out_7095110269361907353[124] = 0.0;
   out_7095110269361907353[125] = 0.0;
   out_7095110269361907353[126] = 0.0;
   out_7095110269361907353[127] = 0.0;
   out_7095110269361907353[128] = 0.0;
   out_7095110269361907353[129] = 0.0;
   out_7095110269361907353[130] = 0.0;
   out_7095110269361907353[131] = 0.0;
   out_7095110269361907353[132] = 0.0;
   out_7095110269361907353[133] = 1.0;
   out_7095110269361907353[134] = 0.0;
   out_7095110269361907353[135] = 0.0;
   out_7095110269361907353[136] = 0.0;
   out_7095110269361907353[137] = 0.0;
   out_7095110269361907353[138] = 0.0;
   out_7095110269361907353[139] = 0.0;
   out_7095110269361907353[140] = 0.0;
   out_7095110269361907353[141] = 0.0;
   out_7095110269361907353[142] = 0.0;
   out_7095110269361907353[143] = 0.0;
   out_7095110269361907353[144] = 0.0;
   out_7095110269361907353[145] = 0.0;
   out_7095110269361907353[146] = 0.0;
   out_7095110269361907353[147] = 0.0;
   out_7095110269361907353[148] = 0.0;
   out_7095110269361907353[149] = 0.0;
   out_7095110269361907353[150] = 0.0;
   out_7095110269361907353[151] = 0.0;
   out_7095110269361907353[152] = 1.0;
   out_7095110269361907353[153] = 0.0;
   out_7095110269361907353[154] = 0.0;
   out_7095110269361907353[155] = 0.0;
   out_7095110269361907353[156] = 0.0;
   out_7095110269361907353[157] = 0.0;
   out_7095110269361907353[158] = 0.0;
   out_7095110269361907353[159] = 0.0;
   out_7095110269361907353[160] = 0.0;
   out_7095110269361907353[161] = 0.0;
   out_7095110269361907353[162] = 0.0;
   out_7095110269361907353[163] = 0.0;
   out_7095110269361907353[164] = 0.0;
   out_7095110269361907353[165] = 0.0;
   out_7095110269361907353[166] = 0.0;
   out_7095110269361907353[167] = 0.0;
   out_7095110269361907353[168] = 0.0;
   out_7095110269361907353[169] = 0.0;
   out_7095110269361907353[170] = 0.0;
   out_7095110269361907353[171] = 1.0;
   out_7095110269361907353[172] = 0.0;
   out_7095110269361907353[173] = 0.0;
   out_7095110269361907353[174] = 0.0;
   out_7095110269361907353[175] = 0.0;
   out_7095110269361907353[176] = 0.0;
   out_7095110269361907353[177] = 0.0;
   out_7095110269361907353[178] = 0.0;
   out_7095110269361907353[179] = 0.0;
   out_7095110269361907353[180] = 0.0;
   out_7095110269361907353[181] = 0.0;
   out_7095110269361907353[182] = 0.0;
   out_7095110269361907353[183] = 0.0;
   out_7095110269361907353[184] = 0.0;
   out_7095110269361907353[185] = 0.0;
   out_7095110269361907353[186] = 0.0;
   out_7095110269361907353[187] = 0.0;
   out_7095110269361907353[188] = 0.0;
   out_7095110269361907353[189] = 0.0;
   out_7095110269361907353[190] = 1.0;
   out_7095110269361907353[191] = 0.0;
   out_7095110269361907353[192] = 0.0;
   out_7095110269361907353[193] = 0.0;
   out_7095110269361907353[194] = 0.0;
   out_7095110269361907353[195] = 0.0;
   out_7095110269361907353[196] = 0.0;
   out_7095110269361907353[197] = 0.0;
   out_7095110269361907353[198] = 0.0;
   out_7095110269361907353[199] = 0.0;
   out_7095110269361907353[200] = 0.0;
   out_7095110269361907353[201] = 0.0;
   out_7095110269361907353[202] = 0.0;
   out_7095110269361907353[203] = 0.0;
   out_7095110269361907353[204] = 0.0;
   out_7095110269361907353[205] = 0.0;
   out_7095110269361907353[206] = 0.0;
   out_7095110269361907353[207] = 0.0;
   out_7095110269361907353[208] = 0.0;
   out_7095110269361907353[209] = 1.0;
   out_7095110269361907353[210] = 0.0;
   out_7095110269361907353[211] = 0.0;
   out_7095110269361907353[212] = 0.0;
   out_7095110269361907353[213] = 0.0;
   out_7095110269361907353[214] = 0.0;
   out_7095110269361907353[215] = 0.0;
   out_7095110269361907353[216] = 0.0;
   out_7095110269361907353[217] = 0.0;
   out_7095110269361907353[218] = 0.0;
   out_7095110269361907353[219] = 0.0;
   out_7095110269361907353[220] = 0.0;
   out_7095110269361907353[221] = 0.0;
   out_7095110269361907353[222] = 0.0;
   out_7095110269361907353[223] = 0.0;
   out_7095110269361907353[224] = 0.0;
   out_7095110269361907353[225] = 0.0;
   out_7095110269361907353[226] = 0.0;
   out_7095110269361907353[227] = 0.0;
   out_7095110269361907353[228] = 1.0;
   out_7095110269361907353[229] = 0.0;
   out_7095110269361907353[230] = 0.0;
   out_7095110269361907353[231] = 0.0;
   out_7095110269361907353[232] = 0.0;
   out_7095110269361907353[233] = 0.0;
   out_7095110269361907353[234] = 0.0;
   out_7095110269361907353[235] = 0.0;
   out_7095110269361907353[236] = 0.0;
   out_7095110269361907353[237] = 0.0;
   out_7095110269361907353[238] = 0.0;
   out_7095110269361907353[239] = 0.0;
   out_7095110269361907353[240] = 0.0;
   out_7095110269361907353[241] = 0.0;
   out_7095110269361907353[242] = 0.0;
   out_7095110269361907353[243] = 0.0;
   out_7095110269361907353[244] = 0.0;
   out_7095110269361907353[245] = 0.0;
   out_7095110269361907353[246] = 0.0;
   out_7095110269361907353[247] = 1.0;
   out_7095110269361907353[248] = 0.0;
   out_7095110269361907353[249] = 0.0;
   out_7095110269361907353[250] = 0.0;
   out_7095110269361907353[251] = 0.0;
   out_7095110269361907353[252] = 0.0;
   out_7095110269361907353[253] = 0.0;
   out_7095110269361907353[254] = 0.0;
   out_7095110269361907353[255] = 0.0;
   out_7095110269361907353[256] = 0.0;
   out_7095110269361907353[257] = 0.0;
   out_7095110269361907353[258] = 0.0;
   out_7095110269361907353[259] = 0.0;
   out_7095110269361907353[260] = 0.0;
   out_7095110269361907353[261] = 0.0;
   out_7095110269361907353[262] = 0.0;
   out_7095110269361907353[263] = 0.0;
   out_7095110269361907353[264] = 0.0;
   out_7095110269361907353[265] = 0.0;
   out_7095110269361907353[266] = 1.0;
   out_7095110269361907353[267] = 0.0;
   out_7095110269361907353[268] = 0.0;
   out_7095110269361907353[269] = 0.0;
   out_7095110269361907353[270] = 0.0;
   out_7095110269361907353[271] = 0.0;
   out_7095110269361907353[272] = 0.0;
   out_7095110269361907353[273] = 0.0;
   out_7095110269361907353[274] = 0.0;
   out_7095110269361907353[275] = 0.0;
   out_7095110269361907353[276] = 0.0;
   out_7095110269361907353[277] = 0.0;
   out_7095110269361907353[278] = 0.0;
   out_7095110269361907353[279] = 0.0;
   out_7095110269361907353[280] = 0.0;
   out_7095110269361907353[281] = 0.0;
   out_7095110269361907353[282] = 0.0;
   out_7095110269361907353[283] = 0.0;
   out_7095110269361907353[284] = 0.0;
   out_7095110269361907353[285] = 1.0;
   out_7095110269361907353[286] = 0.0;
   out_7095110269361907353[287] = 0.0;
   out_7095110269361907353[288] = 0.0;
   out_7095110269361907353[289] = 0.0;
   out_7095110269361907353[290] = 0.0;
   out_7095110269361907353[291] = 0.0;
   out_7095110269361907353[292] = 0.0;
   out_7095110269361907353[293] = 0.0;
   out_7095110269361907353[294] = 0.0;
   out_7095110269361907353[295] = 0.0;
   out_7095110269361907353[296] = 0.0;
   out_7095110269361907353[297] = 0.0;
   out_7095110269361907353[298] = 0.0;
   out_7095110269361907353[299] = 0.0;
   out_7095110269361907353[300] = 0.0;
   out_7095110269361907353[301] = 0.0;
   out_7095110269361907353[302] = 0.0;
   out_7095110269361907353[303] = 0.0;
   out_7095110269361907353[304] = 1.0;
   out_7095110269361907353[305] = 0.0;
   out_7095110269361907353[306] = 0.0;
   out_7095110269361907353[307] = 0.0;
   out_7095110269361907353[308] = 0.0;
   out_7095110269361907353[309] = 0.0;
   out_7095110269361907353[310] = 0.0;
   out_7095110269361907353[311] = 0.0;
   out_7095110269361907353[312] = 0.0;
   out_7095110269361907353[313] = 0.0;
   out_7095110269361907353[314] = 0.0;
   out_7095110269361907353[315] = 0.0;
   out_7095110269361907353[316] = 0.0;
   out_7095110269361907353[317] = 0.0;
   out_7095110269361907353[318] = 0.0;
   out_7095110269361907353[319] = 0.0;
   out_7095110269361907353[320] = 0.0;
   out_7095110269361907353[321] = 0.0;
   out_7095110269361907353[322] = 0.0;
   out_7095110269361907353[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8790411650291825251) {
   out_8790411650291825251[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8790411650291825251[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8790411650291825251[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8790411650291825251[3] = dt*state[12] + state[3];
   out_8790411650291825251[4] = dt*state[13] + state[4];
   out_8790411650291825251[5] = dt*state[14] + state[5];
   out_8790411650291825251[6] = state[6];
   out_8790411650291825251[7] = state[7];
   out_8790411650291825251[8] = state[8];
   out_8790411650291825251[9] = state[9];
   out_8790411650291825251[10] = state[10];
   out_8790411650291825251[11] = state[11];
   out_8790411650291825251[12] = state[12];
   out_8790411650291825251[13] = state[13];
   out_8790411650291825251[14] = state[14];
   out_8790411650291825251[15] = state[15];
   out_8790411650291825251[16] = state[16];
   out_8790411650291825251[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8199992595643310967) {
   out_8199992595643310967[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8199992595643310967[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8199992595643310967[2] = 0;
   out_8199992595643310967[3] = 0;
   out_8199992595643310967[4] = 0;
   out_8199992595643310967[5] = 0;
   out_8199992595643310967[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8199992595643310967[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8199992595643310967[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8199992595643310967[9] = 0;
   out_8199992595643310967[10] = 0;
   out_8199992595643310967[11] = 0;
   out_8199992595643310967[12] = 0;
   out_8199992595643310967[13] = 0;
   out_8199992595643310967[14] = 0;
   out_8199992595643310967[15] = 0;
   out_8199992595643310967[16] = 0;
   out_8199992595643310967[17] = 0;
   out_8199992595643310967[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8199992595643310967[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8199992595643310967[20] = 0;
   out_8199992595643310967[21] = 0;
   out_8199992595643310967[22] = 0;
   out_8199992595643310967[23] = 0;
   out_8199992595643310967[24] = 0;
   out_8199992595643310967[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8199992595643310967[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8199992595643310967[27] = 0;
   out_8199992595643310967[28] = 0;
   out_8199992595643310967[29] = 0;
   out_8199992595643310967[30] = 0;
   out_8199992595643310967[31] = 0;
   out_8199992595643310967[32] = 0;
   out_8199992595643310967[33] = 0;
   out_8199992595643310967[34] = 0;
   out_8199992595643310967[35] = 0;
   out_8199992595643310967[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8199992595643310967[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8199992595643310967[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8199992595643310967[39] = 0;
   out_8199992595643310967[40] = 0;
   out_8199992595643310967[41] = 0;
   out_8199992595643310967[42] = 0;
   out_8199992595643310967[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8199992595643310967[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8199992595643310967[45] = 0;
   out_8199992595643310967[46] = 0;
   out_8199992595643310967[47] = 0;
   out_8199992595643310967[48] = 0;
   out_8199992595643310967[49] = 0;
   out_8199992595643310967[50] = 0;
   out_8199992595643310967[51] = 0;
   out_8199992595643310967[52] = 0;
   out_8199992595643310967[53] = 0;
   out_8199992595643310967[54] = 0;
   out_8199992595643310967[55] = 0;
   out_8199992595643310967[56] = 0;
   out_8199992595643310967[57] = 1;
   out_8199992595643310967[58] = 0;
   out_8199992595643310967[59] = 0;
   out_8199992595643310967[60] = 0;
   out_8199992595643310967[61] = 0;
   out_8199992595643310967[62] = 0;
   out_8199992595643310967[63] = 0;
   out_8199992595643310967[64] = 0;
   out_8199992595643310967[65] = 0;
   out_8199992595643310967[66] = dt;
   out_8199992595643310967[67] = 0;
   out_8199992595643310967[68] = 0;
   out_8199992595643310967[69] = 0;
   out_8199992595643310967[70] = 0;
   out_8199992595643310967[71] = 0;
   out_8199992595643310967[72] = 0;
   out_8199992595643310967[73] = 0;
   out_8199992595643310967[74] = 0;
   out_8199992595643310967[75] = 0;
   out_8199992595643310967[76] = 1;
   out_8199992595643310967[77] = 0;
   out_8199992595643310967[78] = 0;
   out_8199992595643310967[79] = 0;
   out_8199992595643310967[80] = 0;
   out_8199992595643310967[81] = 0;
   out_8199992595643310967[82] = 0;
   out_8199992595643310967[83] = 0;
   out_8199992595643310967[84] = 0;
   out_8199992595643310967[85] = dt;
   out_8199992595643310967[86] = 0;
   out_8199992595643310967[87] = 0;
   out_8199992595643310967[88] = 0;
   out_8199992595643310967[89] = 0;
   out_8199992595643310967[90] = 0;
   out_8199992595643310967[91] = 0;
   out_8199992595643310967[92] = 0;
   out_8199992595643310967[93] = 0;
   out_8199992595643310967[94] = 0;
   out_8199992595643310967[95] = 1;
   out_8199992595643310967[96] = 0;
   out_8199992595643310967[97] = 0;
   out_8199992595643310967[98] = 0;
   out_8199992595643310967[99] = 0;
   out_8199992595643310967[100] = 0;
   out_8199992595643310967[101] = 0;
   out_8199992595643310967[102] = 0;
   out_8199992595643310967[103] = 0;
   out_8199992595643310967[104] = dt;
   out_8199992595643310967[105] = 0;
   out_8199992595643310967[106] = 0;
   out_8199992595643310967[107] = 0;
   out_8199992595643310967[108] = 0;
   out_8199992595643310967[109] = 0;
   out_8199992595643310967[110] = 0;
   out_8199992595643310967[111] = 0;
   out_8199992595643310967[112] = 0;
   out_8199992595643310967[113] = 0;
   out_8199992595643310967[114] = 1;
   out_8199992595643310967[115] = 0;
   out_8199992595643310967[116] = 0;
   out_8199992595643310967[117] = 0;
   out_8199992595643310967[118] = 0;
   out_8199992595643310967[119] = 0;
   out_8199992595643310967[120] = 0;
   out_8199992595643310967[121] = 0;
   out_8199992595643310967[122] = 0;
   out_8199992595643310967[123] = 0;
   out_8199992595643310967[124] = 0;
   out_8199992595643310967[125] = 0;
   out_8199992595643310967[126] = 0;
   out_8199992595643310967[127] = 0;
   out_8199992595643310967[128] = 0;
   out_8199992595643310967[129] = 0;
   out_8199992595643310967[130] = 0;
   out_8199992595643310967[131] = 0;
   out_8199992595643310967[132] = 0;
   out_8199992595643310967[133] = 1;
   out_8199992595643310967[134] = 0;
   out_8199992595643310967[135] = 0;
   out_8199992595643310967[136] = 0;
   out_8199992595643310967[137] = 0;
   out_8199992595643310967[138] = 0;
   out_8199992595643310967[139] = 0;
   out_8199992595643310967[140] = 0;
   out_8199992595643310967[141] = 0;
   out_8199992595643310967[142] = 0;
   out_8199992595643310967[143] = 0;
   out_8199992595643310967[144] = 0;
   out_8199992595643310967[145] = 0;
   out_8199992595643310967[146] = 0;
   out_8199992595643310967[147] = 0;
   out_8199992595643310967[148] = 0;
   out_8199992595643310967[149] = 0;
   out_8199992595643310967[150] = 0;
   out_8199992595643310967[151] = 0;
   out_8199992595643310967[152] = 1;
   out_8199992595643310967[153] = 0;
   out_8199992595643310967[154] = 0;
   out_8199992595643310967[155] = 0;
   out_8199992595643310967[156] = 0;
   out_8199992595643310967[157] = 0;
   out_8199992595643310967[158] = 0;
   out_8199992595643310967[159] = 0;
   out_8199992595643310967[160] = 0;
   out_8199992595643310967[161] = 0;
   out_8199992595643310967[162] = 0;
   out_8199992595643310967[163] = 0;
   out_8199992595643310967[164] = 0;
   out_8199992595643310967[165] = 0;
   out_8199992595643310967[166] = 0;
   out_8199992595643310967[167] = 0;
   out_8199992595643310967[168] = 0;
   out_8199992595643310967[169] = 0;
   out_8199992595643310967[170] = 0;
   out_8199992595643310967[171] = 1;
   out_8199992595643310967[172] = 0;
   out_8199992595643310967[173] = 0;
   out_8199992595643310967[174] = 0;
   out_8199992595643310967[175] = 0;
   out_8199992595643310967[176] = 0;
   out_8199992595643310967[177] = 0;
   out_8199992595643310967[178] = 0;
   out_8199992595643310967[179] = 0;
   out_8199992595643310967[180] = 0;
   out_8199992595643310967[181] = 0;
   out_8199992595643310967[182] = 0;
   out_8199992595643310967[183] = 0;
   out_8199992595643310967[184] = 0;
   out_8199992595643310967[185] = 0;
   out_8199992595643310967[186] = 0;
   out_8199992595643310967[187] = 0;
   out_8199992595643310967[188] = 0;
   out_8199992595643310967[189] = 0;
   out_8199992595643310967[190] = 1;
   out_8199992595643310967[191] = 0;
   out_8199992595643310967[192] = 0;
   out_8199992595643310967[193] = 0;
   out_8199992595643310967[194] = 0;
   out_8199992595643310967[195] = 0;
   out_8199992595643310967[196] = 0;
   out_8199992595643310967[197] = 0;
   out_8199992595643310967[198] = 0;
   out_8199992595643310967[199] = 0;
   out_8199992595643310967[200] = 0;
   out_8199992595643310967[201] = 0;
   out_8199992595643310967[202] = 0;
   out_8199992595643310967[203] = 0;
   out_8199992595643310967[204] = 0;
   out_8199992595643310967[205] = 0;
   out_8199992595643310967[206] = 0;
   out_8199992595643310967[207] = 0;
   out_8199992595643310967[208] = 0;
   out_8199992595643310967[209] = 1;
   out_8199992595643310967[210] = 0;
   out_8199992595643310967[211] = 0;
   out_8199992595643310967[212] = 0;
   out_8199992595643310967[213] = 0;
   out_8199992595643310967[214] = 0;
   out_8199992595643310967[215] = 0;
   out_8199992595643310967[216] = 0;
   out_8199992595643310967[217] = 0;
   out_8199992595643310967[218] = 0;
   out_8199992595643310967[219] = 0;
   out_8199992595643310967[220] = 0;
   out_8199992595643310967[221] = 0;
   out_8199992595643310967[222] = 0;
   out_8199992595643310967[223] = 0;
   out_8199992595643310967[224] = 0;
   out_8199992595643310967[225] = 0;
   out_8199992595643310967[226] = 0;
   out_8199992595643310967[227] = 0;
   out_8199992595643310967[228] = 1;
   out_8199992595643310967[229] = 0;
   out_8199992595643310967[230] = 0;
   out_8199992595643310967[231] = 0;
   out_8199992595643310967[232] = 0;
   out_8199992595643310967[233] = 0;
   out_8199992595643310967[234] = 0;
   out_8199992595643310967[235] = 0;
   out_8199992595643310967[236] = 0;
   out_8199992595643310967[237] = 0;
   out_8199992595643310967[238] = 0;
   out_8199992595643310967[239] = 0;
   out_8199992595643310967[240] = 0;
   out_8199992595643310967[241] = 0;
   out_8199992595643310967[242] = 0;
   out_8199992595643310967[243] = 0;
   out_8199992595643310967[244] = 0;
   out_8199992595643310967[245] = 0;
   out_8199992595643310967[246] = 0;
   out_8199992595643310967[247] = 1;
   out_8199992595643310967[248] = 0;
   out_8199992595643310967[249] = 0;
   out_8199992595643310967[250] = 0;
   out_8199992595643310967[251] = 0;
   out_8199992595643310967[252] = 0;
   out_8199992595643310967[253] = 0;
   out_8199992595643310967[254] = 0;
   out_8199992595643310967[255] = 0;
   out_8199992595643310967[256] = 0;
   out_8199992595643310967[257] = 0;
   out_8199992595643310967[258] = 0;
   out_8199992595643310967[259] = 0;
   out_8199992595643310967[260] = 0;
   out_8199992595643310967[261] = 0;
   out_8199992595643310967[262] = 0;
   out_8199992595643310967[263] = 0;
   out_8199992595643310967[264] = 0;
   out_8199992595643310967[265] = 0;
   out_8199992595643310967[266] = 1;
   out_8199992595643310967[267] = 0;
   out_8199992595643310967[268] = 0;
   out_8199992595643310967[269] = 0;
   out_8199992595643310967[270] = 0;
   out_8199992595643310967[271] = 0;
   out_8199992595643310967[272] = 0;
   out_8199992595643310967[273] = 0;
   out_8199992595643310967[274] = 0;
   out_8199992595643310967[275] = 0;
   out_8199992595643310967[276] = 0;
   out_8199992595643310967[277] = 0;
   out_8199992595643310967[278] = 0;
   out_8199992595643310967[279] = 0;
   out_8199992595643310967[280] = 0;
   out_8199992595643310967[281] = 0;
   out_8199992595643310967[282] = 0;
   out_8199992595643310967[283] = 0;
   out_8199992595643310967[284] = 0;
   out_8199992595643310967[285] = 1;
   out_8199992595643310967[286] = 0;
   out_8199992595643310967[287] = 0;
   out_8199992595643310967[288] = 0;
   out_8199992595643310967[289] = 0;
   out_8199992595643310967[290] = 0;
   out_8199992595643310967[291] = 0;
   out_8199992595643310967[292] = 0;
   out_8199992595643310967[293] = 0;
   out_8199992595643310967[294] = 0;
   out_8199992595643310967[295] = 0;
   out_8199992595643310967[296] = 0;
   out_8199992595643310967[297] = 0;
   out_8199992595643310967[298] = 0;
   out_8199992595643310967[299] = 0;
   out_8199992595643310967[300] = 0;
   out_8199992595643310967[301] = 0;
   out_8199992595643310967[302] = 0;
   out_8199992595643310967[303] = 0;
   out_8199992595643310967[304] = 1;
   out_8199992595643310967[305] = 0;
   out_8199992595643310967[306] = 0;
   out_8199992595643310967[307] = 0;
   out_8199992595643310967[308] = 0;
   out_8199992595643310967[309] = 0;
   out_8199992595643310967[310] = 0;
   out_8199992595643310967[311] = 0;
   out_8199992595643310967[312] = 0;
   out_8199992595643310967[313] = 0;
   out_8199992595643310967[314] = 0;
   out_8199992595643310967[315] = 0;
   out_8199992595643310967[316] = 0;
   out_8199992595643310967[317] = 0;
   out_8199992595643310967[318] = 0;
   out_8199992595643310967[319] = 0;
   out_8199992595643310967[320] = 0;
   out_8199992595643310967[321] = 0;
   out_8199992595643310967[322] = 0;
   out_8199992595643310967[323] = 1;
}
void h_4(double *state, double *unused, double *out_167130695084103136) {
   out_167130695084103136[0] = state[6] + state[9];
   out_167130695084103136[1] = state[7] + state[10];
   out_167130695084103136[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4423111124656923457) {
   out_4423111124656923457[0] = 0;
   out_4423111124656923457[1] = 0;
   out_4423111124656923457[2] = 0;
   out_4423111124656923457[3] = 0;
   out_4423111124656923457[4] = 0;
   out_4423111124656923457[5] = 0;
   out_4423111124656923457[6] = 1;
   out_4423111124656923457[7] = 0;
   out_4423111124656923457[8] = 0;
   out_4423111124656923457[9] = 1;
   out_4423111124656923457[10] = 0;
   out_4423111124656923457[11] = 0;
   out_4423111124656923457[12] = 0;
   out_4423111124656923457[13] = 0;
   out_4423111124656923457[14] = 0;
   out_4423111124656923457[15] = 0;
   out_4423111124656923457[16] = 0;
   out_4423111124656923457[17] = 0;
   out_4423111124656923457[18] = 0;
   out_4423111124656923457[19] = 0;
   out_4423111124656923457[20] = 0;
   out_4423111124656923457[21] = 0;
   out_4423111124656923457[22] = 0;
   out_4423111124656923457[23] = 0;
   out_4423111124656923457[24] = 0;
   out_4423111124656923457[25] = 1;
   out_4423111124656923457[26] = 0;
   out_4423111124656923457[27] = 0;
   out_4423111124656923457[28] = 1;
   out_4423111124656923457[29] = 0;
   out_4423111124656923457[30] = 0;
   out_4423111124656923457[31] = 0;
   out_4423111124656923457[32] = 0;
   out_4423111124656923457[33] = 0;
   out_4423111124656923457[34] = 0;
   out_4423111124656923457[35] = 0;
   out_4423111124656923457[36] = 0;
   out_4423111124656923457[37] = 0;
   out_4423111124656923457[38] = 0;
   out_4423111124656923457[39] = 0;
   out_4423111124656923457[40] = 0;
   out_4423111124656923457[41] = 0;
   out_4423111124656923457[42] = 0;
   out_4423111124656923457[43] = 0;
   out_4423111124656923457[44] = 1;
   out_4423111124656923457[45] = 0;
   out_4423111124656923457[46] = 0;
   out_4423111124656923457[47] = 1;
   out_4423111124656923457[48] = 0;
   out_4423111124656923457[49] = 0;
   out_4423111124656923457[50] = 0;
   out_4423111124656923457[51] = 0;
   out_4423111124656923457[52] = 0;
   out_4423111124656923457[53] = 0;
}
void h_10(double *state, double *unused, double *out_5672710275386582606) {
   out_5672710275386582606[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5672710275386582606[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5672710275386582606[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3306925613797366740) {
   out_3306925613797366740[0] = 0;
   out_3306925613797366740[1] = 9.8100000000000005*cos(state[1]);
   out_3306925613797366740[2] = 0;
   out_3306925613797366740[3] = 0;
   out_3306925613797366740[4] = -state[8];
   out_3306925613797366740[5] = state[7];
   out_3306925613797366740[6] = 0;
   out_3306925613797366740[7] = state[5];
   out_3306925613797366740[8] = -state[4];
   out_3306925613797366740[9] = 0;
   out_3306925613797366740[10] = 0;
   out_3306925613797366740[11] = 0;
   out_3306925613797366740[12] = 1;
   out_3306925613797366740[13] = 0;
   out_3306925613797366740[14] = 0;
   out_3306925613797366740[15] = 1;
   out_3306925613797366740[16] = 0;
   out_3306925613797366740[17] = 0;
   out_3306925613797366740[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3306925613797366740[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3306925613797366740[20] = 0;
   out_3306925613797366740[21] = state[8];
   out_3306925613797366740[22] = 0;
   out_3306925613797366740[23] = -state[6];
   out_3306925613797366740[24] = -state[5];
   out_3306925613797366740[25] = 0;
   out_3306925613797366740[26] = state[3];
   out_3306925613797366740[27] = 0;
   out_3306925613797366740[28] = 0;
   out_3306925613797366740[29] = 0;
   out_3306925613797366740[30] = 0;
   out_3306925613797366740[31] = 1;
   out_3306925613797366740[32] = 0;
   out_3306925613797366740[33] = 0;
   out_3306925613797366740[34] = 1;
   out_3306925613797366740[35] = 0;
   out_3306925613797366740[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3306925613797366740[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3306925613797366740[38] = 0;
   out_3306925613797366740[39] = -state[7];
   out_3306925613797366740[40] = state[6];
   out_3306925613797366740[41] = 0;
   out_3306925613797366740[42] = state[4];
   out_3306925613797366740[43] = -state[3];
   out_3306925613797366740[44] = 0;
   out_3306925613797366740[45] = 0;
   out_3306925613797366740[46] = 0;
   out_3306925613797366740[47] = 0;
   out_3306925613797366740[48] = 0;
   out_3306925613797366740[49] = 0;
   out_3306925613797366740[50] = 1;
   out_3306925613797366740[51] = 0;
   out_3306925613797366740[52] = 0;
   out_3306925613797366740[53] = 1;
}
void h_13(double *state, double *unused, double *out_758489605473032371) {
   out_758489605473032371[0] = state[3];
   out_758489605473032371[1] = state[4];
   out_758489605473032371[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1210837299324590656) {
   out_1210837299324590656[0] = 0;
   out_1210837299324590656[1] = 0;
   out_1210837299324590656[2] = 0;
   out_1210837299324590656[3] = 1;
   out_1210837299324590656[4] = 0;
   out_1210837299324590656[5] = 0;
   out_1210837299324590656[6] = 0;
   out_1210837299324590656[7] = 0;
   out_1210837299324590656[8] = 0;
   out_1210837299324590656[9] = 0;
   out_1210837299324590656[10] = 0;
   out_1210837299324590656[11] = 0;
   out_1210837299324590656[12] = 0;
   out_1210837299324590656[13] = 0;
   out_1210837299324590656[14] = 0;
   out_1210837299324590656[15] = 0;
   out_1210837299324590656[16] = 0;
   out_1210837299324590656[17] = 0;
   out_1210837299324590656[18] = 0;
   out_1210837299324590656[19] = 0;
   out_1210837299324590656[20] = 0;
   out_1210837299324590656[21] = 0;
   out_1210837299324590656[22] = 1;
   out_1210837299324590656[23] = 0;
   out_1210837299324590656[24] = 0;
   out_1210837299324590656[25] = 0;
   out_1210837299324590656[26] = 0;
   out_1210837299324590656[27] = 0;
   out_1210837299324590656[28] = 0;
   out_1210837299324590656[29] = 0;
   out_1210837299324590656[30] = 0;
   out_1210837299324590656[31] = 0;
   out_1210837299324590656[32] = 0;
   out_1210837299324590656[33] = 0;
   out_1210837299324590656[34] = 0;
   out_1210837299324590656[35] = 0;
   out_1210837299324590656[36] = 0;
   out_1210837299324590656[37] = 0;
   out_1210837299324590656[38] = 0;
   out_1210837299324590656[39] = 0;
   out_1210837299324590656[40] = 0;
   out_1210837299324590656[41] = 1;
   out_1210837299324590656[42] = 0;
   out_1210837299324590656[43] = 0;
   out_1210837299324590656[44] = 0;
   out_1210837299324590656[45] = 0;
   out_1210837299324590656[46] = 0;
   out_1210837299324590656[47] = 0;
   out_1210837299324590656[48] = 0;
   out_1210837299324590656[49] = 0;
   out_1210837299324590656[50] = 0;
   out_1210837299324590656[51] = 0;
   out_1210837299324590656[52] = 0;
   out_1210837299324590656[53] = 0;
}
void h_14(double *state, double *unused, double *out_1436265945557377510) {
   out_1436265945557377510[0] = state[6];
   out_1436265945557377510[1] = state[7];
   out_1436265945557377510[2] = state[8];
}
void H_14(double *state, double *unused, double *out_459870268317438928) {
   out_459870268317438928[0] = 0;
   out_459870268317438928[1] = 0;
   out_459870268317438928[2] = 0;
   out_459870268317438928[3] = 0;
   out_459870268317438928[4] = 0;
   out_459870268317438928[5] = 0;
   out_459870268317438928[6] = 1;
   out_459870268317438928[7] = 0;
   out_459870268317438928[8] = 0;
   out_459870268317438928[9] = 0;
   out_459870268317438928[10] = 0;
   out_459870268317438928[11] = 0;
   out_459870268317438928[12] = 0;
   out_459870268317438928[13] = 0;
   out_459870268317438928[14] = 0;
   out_459870268317438928[15] = 0;
   out_459870268317438928[16] = 0;
   out_459870268317438928[17] = 0;
   out_459870268317438928[18] = 0;
   out_459870268317438928[19] = 0;
   out_459870268317438928[20] = 0;
   out_459870268317438928[21] = 0;
   out_459870268317438928[22] = 0;
   out_459870268317438928[23] = 0;
   out_459870268317438928[24] = 0;
   out_459870268317438928[25] = 1;
   out_459870268317438928[26] = 0;
   out_459870268317438928[27] = 0;
   out_459870268317438928[28] = 0;
   out_459870268317438928[29] = 0;
   out_459870268317438928[30] = 0;
   out_459870268317438928[31] = 0;
   out_459870268317438928[32] = 0;
   out_459870268317438928[33] = 0;
   out_459870268317438928[34] = 0;
   out_459870268317438928[35] = 0;
   out_459870268317438928[36] = 0;
   out_459870268317438928[37] = 0;
   out_459870268317438928[38] = 0;
   out_459870268317438928[39] = 0;
   out_459870268317438928[40] = 0;
   out_459870268317438928[41] = 0;
   out_459870268317438928[42] = 0;
   out_459870268317438928[43] = 0;
   out_459870268317438928[44] = 1;
   out_459870268317438928[45] = 0;
   out_459870268317438928[46] = 0;
   out_459870268317438928[47] = 0;
   out_459870268317438928[48] = 0;
   out_459870268317438928[49] = 0;
   out_459870268317438928[50] = 0;
   out_459870268317438928[51] = 0;
   out_459870268317438928[52] = 0;
   out_459870268317438928[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_3168741585565747426) {
  err_fun(nom_x, delta_x, out_3168741585565747426);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8279944419434993053) {
  inv_err_fun(nom_x, true_x, out_8279944419434993053);
}
void pose_H_mod_fun(double *state, double *out_7095110269361907353) {
  H_mod_fun(state, out_7095110269361907353);
}
void pose_f_fun(double *state, double dt, double *out_8790411650291825251) {
  f_fun(state,  dt, out_8790411650291825251);
}
void pose_F_fun(double *state, double dt, double *out_8199992595643310967) {
  F_fun(state,  dt, out_8199992595643310967);
}
void pose_h_4(double *state, double *unused, double *out_167130695084103136) {
  h_4(state, unused, out_167130695084103136);
}
void pose_H_4(double *state, double *unused, double *out_4423111124656923457) {
  H_4(state, unused, out_4423111124656923457);
}
void pose_h_10(double *state, double *unused, double *out_5672710275386582606) {
  h_10(state, unused, out_5672710275386582606);
}
void pose_H_10(double *state, double *unused, double *out_3306925613797366740) {
  H_10(state, unused, out_3306925613797366740);
}
void pose_h_13(double *state, double *unused, double *out_758489605473032371) {
  h_13(state, unused, out_758489605473032371);
}
void pose_H_13(double *state, double *unused, double *out_1210837299324590656) {
  H_13(state, unused, out_1210837299324590656);
}
void pose_h_14(double *state, double *unused, double *out_1436265945557377510) {
  h_14(state, unused, out_1436265945557377510);
}
void pose_H_14(double *state, double *unused, double *out_459870268317438928) {
  H_14(state, unused, out_459870268317438928);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
