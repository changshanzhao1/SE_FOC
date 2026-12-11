/*
 * File: AntiPark.h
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

#ifndef AntiPark_h_
#define AntiPark_h_
#ifndef FOC_VF_Deadtimefeed_COMMON_INCLUDES_
#define FOC_VF_Deadtimefeed_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                /* FOC_VF_Deadtimefeed_COMMON_INCLUDES_ */

/* Block signals for system '<Root>/AntiPark' */
typedef struct {
  real32_T Product2;                   /* '<S1>/Product2' */
  real32_T Product3;                   /* '<S1>/Product3' */
  real32_T Product;                    /* '<S1>/Product' */
  real32_T Product1;                   /* '<S1>/Product1' */
} B_AntiPark_FOC_VF_Deadtimefee_T;

extern void FOC_VF_Deadtimefeed_AntiPark(real32_T rtu_Ud, real32_T rtu_Uq,
  real32_T rtu_sin_sheta_e, real32_T rtu_cos_sheta_e, real32_T *rty_U_alpha,
  real32_T *rty_U_beta, B_AntiPark_FOC_VF_Deadtimefee_T *localB);

#endif                                 /* AntiPark_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
