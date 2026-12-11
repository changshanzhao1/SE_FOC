/*
 * File: AntiPark.c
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

#include "rtwtypes.h"
#include "AntiPark.h"

/* Output and update for atomic system: '<Root>/AntiPark' */
void FOC_VF_Deadtimefeed_AntiPark(real32_T rtu_Ud, real32_T rtu_Uq, real32_T
  rtu_sin_sheta_e, real32_T rtu_cos_sheta_e, real32_T *rty_U_alpha, real32_T
  *rty_U_beta, B_AntiPark_FOC_VF_Deadtimefee_T *localB)
{
  /* Product: '<S1>/Product2' */
  localB->Product2 = rtu_Ud * rtu_sin_sheta_e;

  /* Product: '<S1>/Product3' */
  localB->Product3 = rtu_Uq * rtu_cos_sheta_e;

  /* Sum: '<S1>/Add' */
  *rty_U_beta = localB->Product2 + localB->Product3;

  /* Product: '<S1>/Product' */
  localB->Product = rtu_Ud * rtu_cos_sheta_e;

  /* Product: '<S1>/Product1' */
  localB->Product1 = rtu_Uq * rtu_sin_sheta_e;

  /* Sum: '<S1>/Subtract' */
  *rty_U_alpha = localB->Product - localB->Product1;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
