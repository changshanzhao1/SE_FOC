/*
 * File: FOC_VF_Deadtimefeed_private.h
 *
 * Code generated for Simulink model 'FOC_VF_Deadtimefeed'.
 *
 * Model version                  : 1.60
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Fri Dec 11 15:21:46 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef FOC_VF_Deadtimefeed_private_h_
#define FOC_VF_Deadtimefeed_private_h_
#include "rtwtypes.h"
#include "FOC_VF_Deadtimefeed.h"
#include "FOC_VF_Deadtimefeed_types.h"

extern uint32_T plook_u32ff_evenc(real32_T u, real32_T bp0, real32_T bpSpace,
  uint32_T maxIndex, real32_T *fraction);
extern real32_T intrp1d_fu32fl_pw(uint32_T bpIndex, real32_T frac, const
  real32_T table[]);
extern void FOC_VF_Deadtime_Conpension_Init(DW_Deadtime_Conpension_FOC_VF_T
  *localDW);
extern void FOC_VF_Dead_Deadtime_Conpension(real32_T rtu_U_aplha_in, real32_T
  rtu_U_beta_in, real32_T rtu_ia, real32_T rtu_ib, real32_T rtu_ic, real32_T
  *rty_U_alpha_out, real32_T *rty_U_beta_out, DW_Deadtime_Conpension_FOC_VF_T
  *localDW);

#endif                                 /* FOC_VF_Deadtimefeed_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
