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
void err_fun(double *nom_x, double *delta_x, double *out_2669207855217963479) {
   out_2669207855217963479[0] = delta_x[0] + nom_x[0];
   out_2669207855217963479[1] = delta_x[1] + nom_x[1];
   out_2669207855217963479[2] = delta_x[2] + nom_x[2];
   out_2669207855217963479[3] = delta_x[3] + nom_x[3];
   out_2669207855217963479[4] = delta_x[4] + nom_x[4];
   out_2669207855217963479[5] = delta_x[5] + nom_x[5];
   out_2669207855217963479[6] = delta_x[6] + nom_x[6];
   out_2669207855217963479[7] = delta_x[7] + nom_x[7];
   out_2669207855217963479[8] = delta_x[8] + nom_x[8];
   out_2669207855217963479[9] = delta_x[9] + nom_x[9];
   out_2669207855217963479[10] = delta_x[10] + nom_x[10];
   out_2669207855217963479[11] = delta_x[11] + nom_x[11];
   out_2669207855217963479[12] = delta_x[12] + nom_x[12];
   out_2669207855217963479[13] = delta_x[13] + nom_x[13];
   out_2669207855217963479[14] = delta_x[14] + nom_x[14];
   out_2669207855217963479[15] = delta_x[15] + nom_x[15];
   out_2669207855217963479[16] = delta_x[16] + nom_x[16];
   out_2669207855217963479[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7503025330763723645) {
   out_7503025330763723645[0] = -nom_x[0] + true_x[0];
   out_7503025330763723645[1] = -nom_x[1] + true_x[1];
   out_7503025330763723645[2] = -nom_x[2] + true_x[2];
   out_7503025330763723645[3] = -nom_x[3] + true_x[3];
   out_7503025330763723645[4] = -nom_x[4] + true_x[4];
   out_7503025330763723645[5] = -nom_x[5] + true_x[5];
   out_7503025330763723645[6] = -nom_x[6] + true_x[6];
   out_7503025330763723645[7] = -nom_x[7] + true_x[7];
   out_7503025330763723645[8] = -nom_x[8] + true_x[8];
   out_7503025330763723645[9] = -nom_x[9] + true_x[9];
   out_7503025330763723645[10] = -nom_x[10] + true_x[10];
   out_7503025330763723645[11] = -nom_x[11] + true_x[11];
   out_7503025330763723645[12] = -nom_x[12] + true_x[12];
   out_7503025330763723645[13] = -nom_x[13] + true_x[13];
   out_7503025330763723645[14] = -nom_x[14] + true_x[14];
   out_7503025330763723645[15] = -nom_x[15] + true_x[15];
   out_7503025330763723645[16] = -nom_x[16] + true_x[16];
   out_7503025330763723645[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7009752067199401582) {
   out_7009752067199401582[0] = 1.0;
   out_7009752067199401582[1] = 0.0;
   out_7009752067199401582[2] = 0.0;
   out_7009752067199401582[3] = 0.0;
   out_7009752067199401582[4] = 0.0;
   out_7009752067199401582[5] = 0.0;
   out_7009752067199401582[6] = 0.0;
   out_7009752067199401582[7] = 0.0;
   out_7009752067199401582[8] = 0.0;
   out_7009752067199401582[9] = 0.0;
   out_7009752067199401582[10] = 0.0;
   out_7009752067199401582[11] = 0.0;
   out_7009752067199401582[12] = 0.0;
   out_7009752067199401582[13] = 0.0;
   out_7009752067199401582[14] = 0.0;
   out_7009752067199401582[15] = 0.0;
   out_7009752067199401582[16] = 0.0;
   out_7009752067199401582[17] = 0.0;
   out_7009752067199401582[18] = 0.0;
   out_7009752067199401582[19] = 1.0;
   out_7009752067199401582[20] = 0.0;
   out_7009752067199401582[21] = 0.0;
   out_7009752067199401582[22] = 0.0;
   out_7009752067199401582[23] = 0.0;
   out_7009752067199401582[24] = 0.0;
   out_7009752067199401582[25] = 0.0;
   out_7009752067199401582[26] = 0.0;
   out_7009752067199401582[27] = 0.0;
   out_7009752067199401582[28] = 0.0;
   out_7009752067199401582[29] = 0.0;
   out_7009752067199401582[30] = 0.0;
   out_7009752067199401582[31] = 0.0;
   out_7009752067199401582[32] = 0.0;
   out_7009752067199401582[33] = 0.0;
   out_7009752067199401582[34] = 0.0;
   out_7009752067199401582[35] = 0.0;
   out_7009752067199401582[36] = 0.0;
   out_7009752067199401582[37] = 0.0;
   out_7009752067199401582[38] = 1.0;
   out_7009752067199401582[39] = 0.0;
   out_7009752067199401582[40] = 0.0;
   out_7009752067199401582[41] = 0.0;
   out_7009752067199401582[42] = 0.0;
   out_7009752067199401582[43] = 0.0;
   out_7009752067199401582[44] = 0.0;
   out_7009752067199401582[45] = 0.0;
   out_7009752067199401582[46] = 0.0;
   out_7009752067199401582[47] = 0.0;
   out_7009752067199401582[48] = 0.0;
   out_7009752067199401582[49] = 0.0;
   out_7009752067199401582[50] = 0.0;
   out_7009752067199401582[51] = 0.0;
   out_7009752067199401582[52] = 0.0;
   out_7009752067199401582[53] = 0.0;
   out_7009752067199401582[54] = 0.0;
   out_7009752067199401582[55] = 0.0;
   out_7009752067199401582[56] = 0.0;
   out_7009752067199401582[57] = 1.0;
   out_7009752067199401582[58] = 0.0;
   out_7009752067199401582[59] = 0.0;
   out_7009752067199401582[60] = 0.0;
   out_7009752067199401582[61] = 0.0;
   out_7009752067199401582[62] = 0.0;
   out_7009752067199401582[63] = 0.0;
   out_7009752067199401582[64] = 0.0;
   out_7009752067199401582[65] = 0.0;
   out_7009752067199401582[66] = 0.0;
   out_7009752067199401582[67] = 0.0;
   out_7009752067199401582[68] = 0.0;
   out_7009752067199401582[69] = 0.0;
   out_7009752067199401582[70] = 0.0;
   out_7009752067199401582[71] = 0.0;
   out_7009752067199401582[72] = 0.0;
   out_7009752067199401582[73] = 0.0;
   out_7009752067199401582[74] = 0.0;
   out_7009752067199401582[75] = 0.0;
   out_7009752067199401582[76] = 1.0;
   out_7009752067199401582[77] = 0.0;
   out_7009752067199401582[78] = 0.0;
   out_7009752067199401582[79] = 0.0;
   out_7009752067199401582[80] = 0.0;
   out_7009752067199401582[81] = 0.0;
   out_7009752067199401582[82] = 0.0;
   out_7009752067199401582[83] = 0.0;
   out_7009752067199401582[84] = 0.0;
   out_7009752067199401582[85] = 0.0;
   out_7009752067199401582[86] = 0.0;
   out_7009752067199401582[87] = 0.0;
   out_7009752067199401582[88] = 0.0;
   out_7009752067199401582[89] = 0.0;
   out_7009752067199401582[90] = 0.0;
   out_7009752067199401582[91] = 0.0;
   out_7009752067199401582[92] = 0.0;
   out_7009752067199401582[93] = 0.0;
   out_7009752067199401582[94] = 0.0;
   out_7009752067199401582[95] = 1.0;
   out_7009752067199401582[96] = 0.0;
   out_7009752067199401582[97] = 0.0;
   out_7009752067199401582[98] = 0.0;
   out_7009752067199401582[99] = 0.0;
   out_7009752067199401582[100] = 0.0;
   out_7009752067199401582[101] = 0.0;
   out_7009752067199401582[102] = 0.0;
   out_7009752067199401582[103] = 0.0;
   out_7009752067199401582[104] = 0.0;
   out_7009752067199401582[105] = 0.0;
   out_7009752067199401582[106] = 0.0;
   out_7009752067199401582[107] = 0.0;
   out_7009752067199401582[108] = 0.0;
   out_7009752067199401582[109] = 0.0;
   out_7009752067199401582[110] = 0.0;
   out_7009752067199401582[111] = 0.0;
   out_7009752067199401582[112] = 0.0;
   out_7009752067199401582[113] = 0.0;
   out_7009752067199401582[114] = 1.0;
   out_7009752067199401582[115] = 0.0;
   out_7009752067199401582[116] = 0.0;
   out_7009752067199401582[117] = 0.0;
   out_7009752067199401582[118] = 0.0;
   out_7009752067199401582[119] = 0.0;
   out_7009752067199401582[120] = 0.0;
   out_7009752067199401582[121] = 0.0;
   out_7009752067199401582[122] = 0.0;
   out_7009752067199401582[123] = 0.0;
   out_7009752067199401582[124] = 0.0;
   out_7009752067199401582[125] = 0.0;
   out_7009752067199401582[126] = 0.0;
   out_7009752067199401582[127] = 0.0;
   out_7009752067199401582[128] = 0.0;
   out_7009752067199401582[129] = 0.0;
   out_7009752067199401582[130] = 0.0;
   out_7009752067199401582[131] = 0.0;
   out_7009752067199401582[132] = 0.0;
   out_7009752067199401582[133] = 1.0;
   out_7009752067199401582[134] = 0.0;
   out_7009752067199401582[135] = 0.0;
   out_7009752067199401582[136] = 0.0;
   out_7009752067199401582[137] = 0.0;
   out_7009752067199401582[138] = 0.0;
   out_7009752067199401582[139] = 0.0;
   out_7009752067199401582[140] = 0.0;
   out_7009752067199401582[141] = 0.0;
   out_7009752067199401582[142] = 0.0;
   out_7009752067199401582[143] = 0.0;
   out_7009752067199401582[144] = 0.0;
   out_7009752067199401582[145] = 0.0;
   out_7009752067199401582[146] = 0.0;
   out_7009752067199401582[147] = 0.0;
   out_7009752067199401582[148] = 0.0;
   out_7009752067199401582[149] = 0.0;
   out_7009752067199401582[150] = 0.0;
   out_7009752067199401582[151] = 0.0;
   out_7009752067199401582[152] = 1.0;
   out_7009752067199401582[153] = 0.0;
   out_7009752067199401582[154] = 0.0;
   out_7009752067199401582[155] = 0.0;
   out_7009752067199401582[156] = 0.0;
   out_7009752067199401582[157] = 0.0;
   out_7009752067199401582[158] = 0.0;
   out_7009752067199401582[159] = 0.0;
   out_7009752067199401582[160] = 0.0;
   out_7009752067199401582[161] = 0.0;
   out_7009752067199401582[162] = 0.0;
   out_7009752067199401582[163] = 0.0;
   out_7009752067199401582[164] = 0.0;
   out_7009752067199401582[165] = 0.0;
   out_7009752067199401582[166] = 0.0;
   out_7009752067199401582[167] = 0.0;
   out_7009752067199401582[168] = 0.0;
   out_7009752067199401582[169] = 0.0;
   out_7009752067199401582[170] = 0.0;
   out_7009752067199401582[171] = 1.0;
   out_7009752067199401582[172] = 0.0;
   out_7009752067199401582[173] = 0.0;
   out_7009752067199401582[174] = 0.0;
   out_7009752067199401582[175] = 0.0;
   out_7009752067199401582[176] = 0.0;
   out_7009752067199401582[177] = 0.0;
   out_7009752067199401582[178] = 0.0;
   out_7009752067199401582[179] = 0.0;
   out_7009752067199401582[180] = 0.0;
   out_7009752067199401582[181] = 0.0;
   out_7009752067199401582[182] = 0.0;
   out_7009752067199401582[183] = 0.0;
   out_7009752067199401582[184] = 0.0;
   out_7009752067199401582[185] = 0.0;
   out_7009752067199401582[186] = 0.0;
   out_7009752067199401582[187] = 0.0;
   out_7009752067199401582[188] = 0.0;
   out_7009752067199401582[189] = 0.0;
   out_7009752067199401582[190] = 1.0;
   out_7009752067199401582[191] = 0.0;
   out_7009752067199401582[192] = 0.0;
   out_7009752067199401582[193] = 0.0;
   out_7009752067199401582[194] = 0.0;
   out_7009752067199401582[195] = 0.0;
   out_7009752067199401582[196] = 0.0;
   out_7009752067199401582[197] = 0.0;
   out_7009752067199401582[198] = 0.0;
   out_7009752067199401582[199] = 0.0;
   out_7009752067199401582[200] = 0.0;
   out_7009752067199401582[201] = 0.0;
   out_7009752067199401582[202] = 0.0;
   out_7009752067199401582[203] = 0.0;
   out_7009752067199401582[204] = 0.0;
   out_7009752067199401582[205] = 0.0;
   out_7009752067199401582[206] = 0.0;
   out_7009752067199401582[207] = 0.0;
   out_7009752067199401582[208] = 0.0;
   out_7009752067199401582[209] = 1.0;
   out_7009752067199401582[210] = 0.0;
   out_7009752067199401582[211] = 0.0;
   out_7009752067199401582[212] = 0.0;
   out_7009752067199401582[213] = 0.0;
   out_7009752067199401582[214] = 0.0;
   out_7009752067199401582[215] = 0.0;
   out_7009752067199401582[216] = 0.0;
   out_7009752067199401582[217] = 0.0;
   out_7009752067199401582[218] = 0.0;
   out_7009752067199401582[219] = 0.0;
   out_7009752067199401582[220] = 0.0;
   out_7009752067199401582[221] = 0.0;
   out_7009752067199401582[222] = 0.0;
   out_7009752067199401582[223] = 0.0;
   out_7009752067199401582[224] = 0.0;
   out_7009752067199401582[225] = 0.0;
   out_7009752067199401582[226] = 0.0;
   out_7009752067199401582[227] = 0.0;
   out_7009752067199401582[228] = 1.0;
   out_7009752067199401582[229] = 0.0;
   out_7009752067199401582[230] = 0.0;
   out_7009752067199401582[231] = 0.0;
   out_7009752067199401582[232] = 0.0;
   out_7009752067199401582[233] = 0.0;
   out_7009752067199401582[234] = 0.0;
   out_7009752067199401582[235] = 0.0;
   out_7009752067199401582[236] = 0.0;
   out_7009752067199401582[237] = 0.0;
   out_7009752067199401582[238] = 0.0;
   out_7009752067199401582[239] = 0.0;
   out_7009752067199401582[240] = 0.0;
   out_7009752067199401582[241] = 0.0;
   out_7009752067199401582[242] = 0.0;
   out_7009752067199401582[243] = 0.0;
   out_7009752067199401582[244] = 0.0;
   out_7009752067199401582[245] = 0.0;
   out_7009752067199401582[246] = 0.0;
   out_7009752067199401582[247] = 1.0;
   out_7009752067199401582[248] = 0.0;
   out_7009752067199401582[249] = 0.0;
   out_7009752067199401582[250] = 0.0;
   out_7009752067199401582[251] = 0.0;
   out_7009752067199401582[252] = 0.0;
   out_7009752067199401582[253] = 0.0;
   out_7009752067199401582[254] = 0.0;
   out_7009752067199401582[255] = 0.0;
   out_7009752067199401582[256] = 0.0;
   out_7009752067199401582[257] = 0.0;
   out_7009752067199401582[258] = 0.0;
   out_7009752067199401582[259] = 0.0;
   out_7009752067199401582[260] = 0.0;
   out_7009752067199401582[261] = 0.0;
   out_7009752067199401582[262] = 0.0;
   out_7009752067199401582[263] = 0.0;
   out_7009752067199401582[264] = 0.0;
   out_7009752067199401582[265] = 0.0;
   out_7009752067199401582[266] = 1.0;
   out_7009752067199401582[267] = 0.0;
   out_7009752067199401582[268] = 0.0;
   out_7009752067199401582[269] = 0.0;
   out_7009752067199401582[270] = 0.0;
   out_7009752067199401582[271] = 0.0;
   out_7009752067199401582[272] = 0.0;
   out_7009752067199401582[273] = 0.0;
   out_7009752067199401582[274] = 0.0;
   out_7009752067199401582[275] = 0.0;
   out_7009752067199401582[276] = 0.0;
   out_7009752067199401582[277] = 0.0;
   out_7009752067199401582[278] = 0.0;
   out_7009752067199401582[279] = 0.0;
   out_7009752067199401582[280] = 0.0;
   out_7009752067199401582[281] = 0.0;
   out_7009752067199401582[282] = 0.0;
   out_7009752067199401582[283] = 0.0;
   out_7009752067199401582[284] = 0.0;
   out_7009752067199401582[285] = 1.0;
   out_7009752067199401582[286] = 0.0;
   out_7009752067199401582[287] = 0.0;
   out_7009752067199401582[288] = 0.0;
   out_7009752067199401582[289] = 0.0;
   out_7009752067199401582[290] = 0.0;
   out_7009752067199401582[291] = 0.0;
   out_7009752067199401582[292] = 0.0;
   out_7009752067199401582[293] = 0.0;
   out_7009752067199401582[294] = 0.0;
   out_7009752067199401582[295] = 0.0;
   out_7009752067199401582[296] = 0.0;
   out_7009752067199401582[297] = 0.0;
   out_7009752067199401582[298] = 0.0;
   out_7009752067199401582[299] = 0.0;
   out_7009752067199401582[300] = 0.0;
   out_7009752067199401582[301] = 0.0;
   out_7009752067199401582[302] = 0.0;
   out_7009752067199401582[303] = 0.0;
   out_7009752067199401582[304] = 1.0;
   out_7009752067199401582[305] = 0.0;
   out_7009752067199401582[306] = 0.0;
   out_7009752067199401582[307] = 0.0;
   out_7009752067199401582[308] = 0.0;
   out_7009752067199401582[309] = 0.0;
   out_7009752067199401582[310] = 0.0;
   out_7009752067199401582[311] = 0.0;
   out_7009752067199401582[312] = 0.0;
   out_7009752067199401582[313] = 0.0;
   out_7009752067199401582[314] = 0.0;
   out_7009752067199401582[315] = 0.0;
   out_7009752067199401582[316] = 0.0;
   out_7009752067199401582[317] = 0.0;
   out_7009752067199401582[318] = 0.0;
   out_7009752067199401582[319] = 0.0;
   out_7009752067199401582[320] = 0.0;
   out_7009752067199401582[321] = 0.0;
   out_7009752067199401582[322] = 0.0;
   out_7009752067199401582[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2090329897239419951) {
   out_2090329897239419951[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2090329897239419951[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2090329897239419951[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2090329897239419951[3] = dt*state[12] + state[3];
   out_2090329897239419951[4] = dt*state[13] + state[4];
   out_2090329897239419951[5] = dt*state[14] + state[5];
   out_2090329897239419951[6] = state[6];
   out_2090329897239419951[7] = state[7];
   out_2090329897239419951[8] = state[8];
   out_2090329897239419951[9] = state[9];
   out_2090329897239419951[10] = state[10];
   out_2090329897239419951[11] = state[11];
   out_2090329897239419951[12] = state[12];
   out_2090329897239419951[13] = state[13];
   out_2090329897239419951[14] = state[14];
   out_2090329897239419951[15] = state[15];
   out_2090329897239419951[16] = state[16];
   out_2090329897239419951[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7476132759330390913) {
   out_7476132759330390913[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7476132759330390913[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7476132759330390913[2] = 0;
   out_7476132759330390913[3] = 0;
   out_7476132759330390913[4] = 0;
   out_7476132759330390913[5] = 0;
   out_7476132759330390913[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7476132759330390913[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7476132759330390913[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7476132759330390913[9] = 0;
   out_7476132759330390913[10] = 0;
   out_7476132759330390913[11] = 0;
   out_7476132759330390913[12] = 0;
   out_7476132759330390913[13] = 0;
   out_7476132759330390913[14] = 0;
   out_7476132759330390913[15] = 0;
   out_7476132759330390913[16] = 0;
   out_7476132759330390913[17] = 0;
   out_7476132759330390913[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7476132759330390913[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7476132759330390913[20] = 0;
   out_7476132759330390913[21] = 0;
   out_7476132759330390913[22] = 0;
   out_7476132759330390913[23] = 0;
   out_7476132759330390913[24] = 0;
   out_7476132759330390913[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7476132759330390913[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7476132759330390913[27] = 0;
   out_7476132759330390913[28] = 0;
   out_7476132759330390913[29] = 0;
   out_7476132759330390913[30] = 0;
   out_7476132759330390913[31] = 0;
   out_7476132759330390913[32] = 0;
   out_7476132759330390913[33] = 0;
   out_7476132759330390913[34] = 0;
   out_7476132759330390913[35] = 0;
   out_7476132759330390913[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7476132759330390913[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7476132759330390913[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7476132759330390913[39] = 0;
   out_7476132759330390913[40] = 0;
   out_7476132759330390913[41] = 0;
   out_7476132759330390913[42] = 0;
   out_7476132759330390913[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7476132759330390913[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7476132759330390913[45] = 0;
   out_7476132759330390913[46] = 0;
   out_7476132759330390913[47] = 0;
   out_7476132759330390913[48] = 0;
   out_7476132759330390913[49] = 0;
   out_7476132759330390913[50] = 0;
   out_7476132759330390913[51] = 0;
   out_7476132759330390913[52] = 0;
   out_7476132759330390913[53] = 0;
   out_7476132759330390913[54] = 0;
   out_7476132759330390913[55] = 0;
   out_7476132759330390913[56] = 0;
   out_7476132759330390913[57] = 1;
   out_7476132759330390913[58] = 0;
   out_7476132759330390913[59] = 0;
   out_7476132759330390913[60] = 0;
   out_7476132759330390913[61] = 0;
   out_7476132759330390913[62] = 0;
   out_7476132759330390913[63] = 0;
   out_7476132759330390913[64] = 0;
   out_7476132759330390913[65] = 0;
   out_7476132759330390913[66] = dt;
   out_7476132759330390913[67] = 0;
   out_7476132759330390913[68] = 0;
   out_7476132759330390913[69] = 0;
   out_7476132759330390913[70] = 0;
   out_7476132759330390913[71] = 0;
   out_7476132759330390913[72] = 0;
   out_7476132759330390913[73] = 0;
   out_7476132759330390913[74] = 0;
   out_7476132759330390913[75] = 0;
   out_7476132759330390913[76] = 1;
   out_7476132759330390913[77] = 0;
   out_7476132759330390913[78] = 0;
   out_7476132759330390913[79] = 0;
   out_7476132759330390913[80] = 0;
   out_7476132759330390913[81] = 0;
   out_7476132759330390913[82] = 0;
   out_7476132759330390913[83] = 0;
   out_7476132759330390913[84] = 0;
   out_7476132759330390913[85] = dt;
   out_7476132759330390913[86] = 0;
   out_7476132759330390913[87] = 0;
   out_7476132759330390913[88] = 0;
   out_7476132759330390913[89] = 0;
   out_7476132759330390913[90] = 0;
   out_7476132759330390913[91] = 0;
   out_7476132759330390913[92] = 0;
   out_7476132759330390913[93] = 0;
   out_7476132759330390913[94] = 0;
   out_7476132759330390913[95] = 1;
   out_7476132759330390913[96] = 0;
   out_7476132759330390913[97] = 0;
   out_7476132759330390913[98] = 0;
   out_7476132759330390913[99] = 0;
   out_7476132759330390913[100] = 0;
   out_7476132759330390913[101] = 0;
   out_7476132759330390913[102] = 0;
   out_7476132759330390913[103] = 0;
   out_7476132759330390913[104] = dt;
   out_7476132759330390913[105] = 0;
   out_7476132759330390913[106] = 0;
   out_7476132759330390913[107] = 0;
   out_7476132759330390913[108] = 0;
   out_7476132759330390913[109] = 0;
   out_7476132759330390913[110] = 0;
   out_7476132759330390913[111] = 0;
   out_7476132759330390913[112] = 0;
   out_7476132759330390913[113] = 0;
   out_7476132759330390913[114] = 1;
   out_7476132759330390913[115] = 0;
   out_7476132759330390913[116] = 0;
   out_7476132759330390913[117] = 0;
   out_7476132759330390913[118] = 0;
   out_7476132759330390913[119] = 0;
   out_7476132759330390913[120] = 0;
   out_7476132759330390913[121] = 0;
   out_7476132759330390913[122] = 0;
   out_7476132759330390913[123] = 0;
   out_7476132759330390913[124] = 0;
   out_7476132759330390913[125] = 0;
   out_7476132759330390913[126] = 0;
   out_7476132759330390913[127] = 0;
   out_7476132759330390913[128] = 0;
   out_7476132759330390913[129] = 0;
   out_7476132759330390913[130] = 0;
   out_7476132759330390913[131] = 0;
   out_7476132759330390913[132] = 0;
   out_7476132759330390913[133] = 1;
   out_7476132759330390913[134] = 0;
   out_7476132759330390913[135] = 0;
   out_7476132759330390913[136] = 0;
   out_7476132759330390913[137] = 0;
   out_7476132759330390913[138] = 0;
   out_7476132759330390913[139] = 0;
   out_7476132759330390913[140] = 0;
   out_7476132759330390913[141] = 0;
   out_7476132759330390913[142] = 0;
   out_7476132759330390913[143] = 0;
   out_7476132759330390913[144] = 0;
   out_7476132759330390913[145] = 0;
   out_7476132759330390913[146] = 0;
   out_7476132759330390913[147] = 0;
   out_7476132759330390913[148] = 0;
   out_7476132759330390913[149] = 0;
   out_7476132759330390913[150] = 0;
   out_7476132759330390913[151] = 0;
   out_7476132759330390913[152] = 1;
   out_7476132759330390913[153] = 0;
   out_7476132759330390913[154] = 0;
   out_7476132759330390913[155] = 0;
   out_7476132759330390913[156] = 0;
   out_7476132759330390913[157] = 0;
   out_7476132759330390913[158] = 0;
   out_7476132759330390913[159] = 0;
   out_7476132759330390913[160] = 0;
   out_7476132759330390913[161] = 0;
   out_7476132759330390913[162] = 0;
   out_7476132759330390913[163] = 0;
   out_7476132759330390913[164] = 0;
   out_7476132759330390913[165] = 0;
   out_7476132759330390913[166] = 0;
   out_7476132759330390913[167] = 0;
   out_7476132759330390913[168] = 0;
   out_7476132759330390913[169] = 0;
   out_7476132759330390913[170] = 0;
   out_7476132759330390913[171] = 1;
   out_7476132759330390913[172] = 0;
   out_7476132759330390913[173] = 0;
   out_7476132759330390913[174] = 0;
   out_7476132759330390913[175] = 0;
   out_7476132759330390913[176] = 0;
   out_7476132759330390913[177] = 0;
   out_7476132759330390913[178] = 0;
   out_7476132759330390913[179] = 0;
   out_7476132759330390913[180] = 0;
   out_7476132759330390913[181] = 0;
   out_7476132759330390913[182] = 0;
   out_7476132759330390913[183] = 0;
   out_7476132759330390913[184] = 0;
   out_7476132759330390913[185] = 0;
   out_7476132759330390913[186] = 0;
   out_7476132759330390913[187] = 0;
   out_7476132759330390913[188] = 0;
   out_7476132759330390913[189] = 0;
   out_7476132759330390913[190] = 1;
   out_7476132759330390913[191] = 0;
   out_7476132759330390913[192] = 0;
   out_7476132759330390913[193] = 0;
   out_7476132759330390913[194] = 0;
   out_7476132759330390913[195] = 0;
   out_7476132759330390913[196] = 0;
   out_7476132759330390913[197] = 0;
   out_7476132759330390913[198] = 0;
   out_7476132759330390913[199] = 0;
   out_7476132759330390913[200] = 0;
   out_7476132759330390913[201] = 0;
   out_7476132759330390913[202] = 0;
   out_7476132759330390913[203] = 0;
   out_7476132759330390913[204] = 0;
   out_7476132759330390913[205] = 0;
   out_7476132759330390913[206] = 0;
   out_7476132759330390913[207] = 0;
   out_7476132759330390913[208] = 0;
   out_7476132759330390913[209] = 1;
   out_7476132759330390913[210] = 0;
   out_7476132759330390913[211] = 0;
   out_7476132759330390913[212] = 0;
   out_7476132759330390913[213] = 0;
   out_7476132759330390913[214] = 0;
   out_7476132759330390913[215] = 0;
   out_7476132759330390913[216] = 0;
   out_7476132759330390913[217] = 0;
   out_7476132759330390913[218] = 0;
   out_7476132759330390913[219] = 0;
   out_7476132759330390913[220] = 0;
   out_7476132759330390913[221] = 0;
   out_7476132759330390913[222] = 0;
   out_7476132759330390913[223] = 0;
   out_7476132759330390913[224] = 0;
   out_7476132759330390913[225] = 0;
   out_7476132759330390913[226] = 0;
   out_7476132759330390913[227] = 0;
   out_7476132759330390913[228] = 1;
   out_7476132759330390913[229] = 0;
   out_7476132759330390913[230] = 0;
   out_7476132759330390913[231] = 0;
   out_7476132759330390913[232] = 0;
   out_7476132759330390913[233] = 0;
   out_7476132759330390913[234] = 0;
   out_7476132759330390913[235] = 0;
   out_7476132759330390913[236] = 0;
   out_7476132759330390913[237] = 0;
   out_7476132759330390913[238] = 0;
   out_7476132759330390913[239] = 0;
   out_7476132759330390913[240] = 0;
   out_7476132759330390913[241] = 0;
   out_7476132759330390913[242] = 0;
   out_7476132759330390913[243] = 0;
   out_7476132759330390913[244] = 0;
   out_7476132759330390913[245] = 0;
   out_7476132759330390913[246] = 0;
   out_7476132759330390913[247] = 1;
   out_7476132759330390913[248] = 0;
   out_7476132759330390913[249] = 0;
   out_7476132759330390913[250] = 0;
   out_7476132759330390913[251] = 0;
   out_7476132759330390913[252] = 0;
   out_7476132759330390913[253] = 0;
   out_7476132759330390913[254] = 0;
   out_7476132759330390913[255] = 0;
   out_7476132759330390913[256] = 0;
   out_7476132759330390913[257] = 0;
   out_7476132759330390913[258] = 0;
   out_7476132759330390913[259] = 0;
   out_7476132759330390913[260] = 0;
   out_7476132759330390913[261] = 0;
   out_7476132759330390913[262] = 0;
   out_7476132759330390913[263] = 0;
   out_7476132759330390913[264] = 0;
   out_7476132759330390913[265] = 0;
   out_7476132759330390913[266] = 1;
   out_7476132759330390913[267] = 0;
   out_7476132759330390913[268] = 0;
   out_7476132759330390913[269] = 0;
   out_7476132759330390913[270] = 0;
   out_7476132759330390913[271] = 0;
   out_7476132759330390913[272] = 0;
   out_7476132759330390913[273] = 0;
   out_7476132759330390913[274] = 0;
   out_7476132759330390913[275] = 0;
   out_7476132759330390913[276] = 0;
   out_7476132759330390913[277] = 0;
   out_7476132759330390913[278] = 0;
   out_7476132759330390913[279] = 0;
   out_7476132759330390913[280] = 0;
   out_7476132759330390913[281] = 0;
   out_7476132759330390913[282] = 0;
   out_7476132759330390913[283] = 0;
   out_7476132759330390913[284] = 0;
   out_7476132759330390913[285] = 1;
   out_7476132759330390913[286] = 0;
   out_7476132759330390913[287] = 0;
   out_7476132759330390913[288] = 0;
   out_7476132759330390913[289] = 0;
   out_7476132759330390913[290] = 0;
   out_7476132759330390913[291] = 0;
   out_7476132759330390913[292] = 0;
   out_7476132759330390913[293] = 0;
   out_7476132759330390913[294] = 0;
   out_7476132759330390913[295] = 0;
   out_7476132759330390913[296] = 0;
   out_7476132759330390913[297] = 0;
   out_7476132759330390913[298] = 0;
   out_7476132759330390913[299] = 0;
   out_7476132759330390913[300] = 0;
   out_7476132759330390913[301] = 0;
   out_7476132759330390913[302] = 0;
   out_7476132759330390913[303] = 0;
   out_7476132759330390913[304] = 1;
   out_7476132759330390913[305] = 0;
   out_7476132759330390913[306] = 0;
   out_7476132759330390913[307] = 0;
   out_7476132759330390913[308] = 0;
   out_7476132759330390913[309] = 0;
   out_7476132759330390913[310] = 0;
   out_7476132759330390913[311] = 0;
   out_7476132759330390913[312] = 0;
   out_7476132759330390913[313] = 0;
   out_7476132759330390913[314] = 0;
   out_7476132759330390913[315] = 0;
   out_7476132759330390913[316] = 0;
   out_7476132759330390913[317] = 0;
   out_7476132759330390913[318] = 0;
   out_7476132759330390913[319] = 0;
   out_7476132759330390913[320] = 0;
   out_7476132759330390913[321] = 0;
   out_7476132759330390913[322] = 0;
   out_7476132759330390913[323] = 1;
}
void h_4(double *state, double *unused, double *out_3230001926833584148) {
   out_3230001926833584148[0] = state[6] + state[9];
   out_3230001926833584148[1] = state[7] + state[10];
   out_3230001926833584148[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8906826709803797356) {
   out_8906826709803797356[0] = 0;
   out_8906826709803797356[1] = 0;
   out_8906826709803797356[2] = 0;
   out_8906826709803797356[3] = 0;
   out_8906826709803797356[4] = 0;
   out_8906826709803797356[5] = 0;
   out_8906826709803797356[6] = 1;
   out_8906826709803797356[7] = 0;
   out_8906826709803797356[8] = 0;
   out_8906826709803797356[9] = 1;
   out_8906826709803797356[10] = 0;
   out_8906826709803797356[11] = 0;
   out_8906826709803797356[12] = 0;
   out_8906826709803797356[13] = 0;
   out_8906826709803797356[14] = 0;
   out_8906826709803797356[15] = 0;
   out_8906826709803797356[16] = 0;
   out_8906826709803797356[17] = 0;
   out_8906826709803797356[18] = 0;
   out_8906826709803797356[19] = 0;
   out_8906826709803797356[20] = 0;
   out_8906826709803797356[21] = 0;
   out_8906826709803797356[22] = 0;
   out_8906826709803797356[23] = 0;
   out_8906826709803797356[24] = 0;
   out_8906826709803797356[25] = 1;
   out_8906826709803797356[26] = 0;
   out_8906826709803797356[27] = 0;
   out_8906826709803797356[28] = 1;
   out_8906826709803797356[29] = 0;
   out_8906826709803797356[30] = 0;
   out_8906826709803797356[31] = 0;
   out_8906826709803797356[32] = 0;
   out_8906826709803797356[33] = 0;
   out_8906826709803797356[34] = 0;
   out_8906826709803797356[35] = 0;
   out_8906826709803797356[36] = 0;
   out_8906826709803797356[37] = 0;
   out_8906826709803797356[38] = 0;
   out_8906826709803797356[39] = 0;
   out_8906826709803797356[40] = 0;
   out_8906826709803797356[41] = 0;
   out_8906826709803797356[42] = 0;
   out_8906826709803797356[43] = 0;
   out_8906826709803797356[44] = 1;
   out_8906826709803797356[45] = 0;
   out_8906826709803797356[46] = 0;
   out_8906826709803797356[47] = 1;
   out_8906826709803797356[48] = 0;
   out_8906826709803797356[49] = 0;
   out_8906826709803797356[50] = 0;
   out_8906826709803797356[51] = 0;
   out_8906826709803797356[52] = 0;
   out_8906826709803797356[53] = 0;
}
void h_10(double *state, double *unused, double *out_7713237052809688563) {
   out_7713237052809688563[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7713237052809688563[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7713237052809688563[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4207587204496055821) {
   out_4207587204496055821[0] = 0;
   out_4207587204496055821[1] = 9.8100000000000005*cos(state[1]);
   out_4207587204496055821[2] = 0;
   out_4207587204496055821[3] = 0;
   out_4207587204496055821[4] = -state[8];
   out_4207587204496055821[5] = state[7];
   out_4207587204496055821[6] = 0;
   out_4207587204496055821[7] = state[5];
   out_4207587204496055821[8] = -state[4];
   out_4207587204496055821[9] = 0;
   out_4207587204496055821[10] = 0;
   out_4207587204496055821[11] = 0;
   out_4207587204496055821[12] = 1;
   out_4207587204496055821[13] = 0;
   out_4207587204496055821[14] = 0;
   out_4207587204496055821[15] = 1;
   out_4207587204496055821[16] = 0;
   out_4207587204496055821[17] = 0;
   out_4207587204496055821[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4207587204496055821[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4207587204496055821[20] = 0;
   out_4207587204496055821[21] = state[8];
   out_4207587204496055821[22] = 0;
   out_4207587204496055821[23] = -state[6];
   out_4207587204496055821[24] = -state[5];
   out_4207587204496055821[25] = 0;
   out_4207587204496055821[26] = state[3];
   out_4207587204496055821[27] = 0;
   out_4207587204496055821[28] = 0;
   out_4207587204496055821[29] = 0;
   out_4207587204496055821[30] = 0;
   out_4207587204496055821[31] = 1;
   out_4207587204496055821[32] = 0;
   out_4207587204496055821[33] = 0;
   out_4207587204496055821[34] = 1;
   out_4207587204496055821[35] = 0;
   out_4207587204496055821[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4207587204496055821[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4207587204496055821[38] = 0;
   out_4207587204496055821[39] = -state[7];
   out_4207587204496055821[40] = state[6];
   out_4207587204496055821[41] = 0;
   out_4207587204496055821[42] = state[4];
   out_4207587204496055821[43] = -state[3];
   out_4207587204496055821[44] = 0;
   out_4207587204496055821[45] = 0;
   out_4207587204496055821[46] = 0;
   out_4207587204496055821[47] = 0;
   out_4207587204496055821[48] = 0;
   out_4207587204496055821[49] = 0;
   out_4207587204496055821[50] = 1;
   out_4207587204496055821[51] = 0;
   out_4207587204496055821[52] = 0;
   out_4207587204496055821[53] = 1;
}
void h_13(double *state, double *unused, double *out_8044796475898841184) {
   out_8044796475898841184[0] = state[3];
   out_8044796475898841184[1] = state[4];
   out_8044796475898841184[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5694552884471464555) {
   out_5694552884471464555[0] = 0;
   out_5694552884471464555[1] = 0;
   out_5694552884471464555[2] = 0;
   out_5694552884471464555[3] = 1;
   out_5694552884471464555[4] = 0;
   out_5694552884471464555[5] = 0;
   out_5694552884471464555[6] = 0;
   out_5694552884471464555[7] = 0;
   out_5694552884471464555[8] = 0;
   out_5694552884471464555[9] = 0;
   out_5694552884471464555[10] = 0;
   out_5694552884471464555[11] = 0;
   out_5694552884471464555[12] = 0;
   out_5694552884471464555[13] = 0;
   out_5694552884471464555[14] = 0;
   out_5694552884471464555[15] = 0;
   out_5694552884471464555[16] = 0;
   out_5694552884471464555[17] = 0;
   out_5694552884471464555[18] = 0;
   out_5694552884471464555[19] = 0;
   out_5694552884471464555[20] = 0;
   out_5694552884471464555[21] = 0;
   out_5694552884471464555[22] = 1;
   out_5694552884471464555[23] = 0;
   out_5694552884471464555[24] = 0;
   out_5694552884471464555[25] = 0;
   out_5694552884471464555[26] = 0;
   out_5694552884471464555[27] = 0;
   out_5694552884471464555[28] = 0;
   out_5694552884471464555[29] = 0;
   out_5694552884471464555[30] = 0;
   out_5694552884471464555[31] = 0;
   out_5694552884471464555[32] = 0;
   out_5694552884471464555[33] = 0;
   out_5694552884471464555[34] = 0;
   out_5694552884471464555[35] = 0;
   out_5694552884471464555[36] = 0;
   out_5694552884471464555[37] = 0;
   out_5694552884471464555[38] = 0;
   out_5694552884471464555[39] = 0;
   out_5694552884471464555[40] = 0;
   out_5694552884471464555[41] = 1;
   out_5694552884471464555[42] = 0;
   out_5694552884471464555[43] = 0;
   out_5694552884471464555[44] = 0;
   out_5694552884471464555[45] = 0;
   out_5694552884471464555[46] = 0;
   out_5694552884471464555[47] = 0;
   out_5694552884471464555[48] = 0;
   out_5694552884471464555[49] = 0;
   out_5694552884471464555[50] = 0;
   out_5694552884471464555[51] = 0;
   out_5694552884471464555[52] = 0;
   out_5694552884471464555[53] = 0;
}
void h_14(double *state, double *unused, double *out_1765240913293509290) {
   out_1765240913293509290[0] = state[6];
   out_1765240913293509290[1] = state[7];
   out_1765240913293509290[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4943585853464312827) {
   out_4943585853464312827[0] = 0;
   out_4943585853464312827[1] = 0;
   out_4943585853464312827[2] = 0;
   out_4943585853464312827[3] = 0;
   out_4943585853464312827[4] = 0;
   out_4943585853464312827[5] = 0;
   out_4943585853464312827[6] = 1;
   out_4943585853464312827[7] = 0;
   out_4943585853464312827[8] = 0;
   out_4943585853464312827[9] = 0;
   out_4943585853464312827[10] = 0;
   out_4943585853464312827[11] = 0;
   out_4943585853464312827[12] = 0;
   out_4943585853464312827[13] = 0;
   out_4943585853464312827[14] = 0;
   out_4943585853464312827[15] = 0;
   out_4943585853464312827[16] = 0;
   out_4943585853464312827[17] = 0;
   out_4943585853464312827[18] = 0;
   out_4943585853464312827[19] = 0;
   out_4943585853464312827[20] = 0;
   out_4943585853464312827[21] = 0;
   out_4943585853464312827[22] = 0;
   out_4943585853464312827[23] = 0;
   out_4943585853464312827[24] = 0;
   out_4943585853464312827[25] = 1;
   out_4943585853464312827[26] = 0;
   out_4943585853464312827[27] = 0;
   out_4943585853464312827[28] = 0;
   out_4943585853464312827[29] = 0;
   out_4943585853464312827[30] = 0;
   out_4943585853464312827[31] = 0;
   out_4943585853464312827[32] = 0;
   out_4943585853464312827[33] = 0;
   out_4943585853464312827[34] = 0;
   out_4943585853464312827[35] = 0;
   out_4943585853464312827[36] = 0;
   out_4943585853464312827[37] = 0;
   out_4943585853464312827[38] = 0;
   out_4943585853464312827[39] = 0;
   out_4943585853464312827[40] = 0;
   out_4943585853464312827[41] = 0;
   out_4943585853464312827[42] = 0;
   out_4943585853464312827[43] = 0;
   out_4943585853464312827[44] = 1;
   out_4943585853464312827[45] = 0;
   out_4943585853464312827[46] = 0;
   out_4943585853464312827[47] = 0;
   out_4943585853464312827[48] = 0;
   out_4943585853464312827[49] = 0;
   out_4943585853464312827[50] = 0;
   out_4943585853464312827[51] = 0;
   out_4943585853464312827[52] = 0;
   out_4943585853464312827[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2669207855217963479) {
  err_fun(nom_x, delta_x, out_2669207855217963479);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7503025330763723645) {
  inv_err_fun(nom_x, true_x, out_7503025330763723645);
}
void pose_H_mod_fun(double *state, double *out_7009752067199401582) {
  H_mod_fun(state, out_7009752067199401582);
}
void pose_f_fun(double *state, double dt, double *out_2090329897239419951) {
  f_fun(state,  dt, out_2090329897239419951);
}
void pose_F_fun(double *state, double dt, double *out_7476132759330390913) {
  F_fun(state,  dt, out_7476132759330390913);
}
void pose_h_4(double *state, double *unused, double *out_3230001926833584148) {
  h_4(state, unused, out_3230001926833584148);
}
void pose_H_4(double *state, double *unused, double *out_8906826709803797356) {
  H_4(state, unused, out_8906826709803797356);
}
void pose_h_10(double *state, double *unused, double *out_7713237052809688563) {
  h_10(state, unused, out_7713237052809688563);
}
void pose_H_10(double *state, double *unused, double *out_4207587204496055821) {
  H_10(state, unused, out_4207587204496055821);
}
void pose_h_13(double *state, double *unused, double *out_8044796475898841184) {
  h_13(state, unused, out_8044796475898841184);
}
void pose_H_13(double *state, double *unused, double *out_5694552884471464555) {
  H_13(state, unused, out_5694552884471464555);
}
void pose_h_14(double *state, double *unused, double *out_1765240913293509290) {
  h_14(state, unused, out_1765240913293509290);
}
void pose_H_14(double *state, double *unused, double *out_4943585853464312827) {
  H_14(state, unused, out_4943585853464312827);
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
