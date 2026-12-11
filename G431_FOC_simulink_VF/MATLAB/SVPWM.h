/*
 * File: SVPWM.h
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

#ifndef SVPWM_h_
#define SVPWM_h_
#ifndef FOC_VF_Deadtimefeed_COMMON_INCLUDES_
#define FOC_VF_Deadtimefeed_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                /* FOC_VF_Deadtimefeed_COMMON_INCLUDES_ */

extern void FOC_VF_Deadtimefeed_SVPWM(real32_T rtu_U_alpha, real32_T rtu_U_beta,
  real32_T rty_Tabc[3], uint8_T *rty_Sector);

#endif                                 /* SVPWM_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
