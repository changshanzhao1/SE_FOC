/*
 * File: SVPWM.c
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
#include "SVPWM.h"

/* Output and update for atomic system: '<Root>/SVPWM' */
void FOC_VF_Deadtimefeed_SVPWM(real32_T rtu_U_alpha, real32_T rtu_U_beta,
  real32_T rty_Tabc[3], uint8_T *rty_Sector)
{
  /* MATLAB Function: '<S5>/Sector_Detection' */
  switch ((((-1.73205078F * rtu_U_alpha - rtu_U_beta > 0.0F) << 2) +
           ((1.73205078F * rtu_U_alpha - rtu_U_beta > 0.0F) << 1)) + (rtu_U_beta
           > 0.0F)) {
   case 3:
    *rty_Sector = 1U;
    break;

   case 1:
    *rty_Sector = 2U;
    break;

   case 5:
    *rty_Sector = 3U;
    break;

   case 4:
    *rty_Sector = 4U;
    break;

   case 6:
    *rty_Sector = 5U;
    break;

   case 2:
    *rty_Sector = 6U;
    break;

   default:
    *rty_Sector = 0U;
    break;
  }

  /* End of MATLAB Function: '<S5>/Sector_Detection' */

  /* MATLAB Function: '<S5>/SVPWM_Dwell' incorporates:
   *  Constant: '<S5>/Motor_Ts'
   */
  rty_Tabc[0] = 0.0F;
  rty_Tabc[1] = 0.0F;
  rty_Tabc[2] = 0.0F;
  switch (*rty_Sector) {
   case 1:
    {
      real32_T K;
      real32_T T4;
      real32_T T6;
      T4 = (0.866025388F * rtu_U_alpha - rtu_U_beta / 2.0F) * 7.2168782E-6F;
      T6 = 7.2168782E-6F * rtu_U_beta;
      K = T4 + T6;
      if (K > 0.0001F) {
        T4 = T4 / K * 0.0001F;
        T6 = T6 / K * 0.0001F;
        K = 0.0F;
      } else {
        K = (0.0001F - K) / 2.0F;
      }

      K /= 2.0F;
      rty_Tabc[0] = (T4 + T6) / 2.0F + K;
      rty_Tabc[1] = T6 / 2.0F + K;
      rty_Tabc[2] = K;
    }
    break;

   case 2:
    {
      real32_T K;
      real32_T T4;
      real32_T T6;
      T6 = (0.866025388F * rtu_U_alpha + rtu_U_beta / 2.0F) * 7.2168782E-6F;
      T4 = (0.866025388F * rtu_U_alpha - rtu_U_beta / 2.0F) * -7.2168782E-6F;
      K = T6 + T4;
      if (K > 0.0001F) {
        T6 = T6 / K * 0.0001F;
        T4 = T4 / K * 0.0001F;
        K = 0.0F;
      } else {
        K = (0.0001F - K) / 2.0F;
      }

      K /= 2.0F;
      rty_Tabc[0] = T6 / 2.0F + K;
      rty_Tabc[1] = (T6 + T4) / 2.0F + K;
      rty_Tabc[2] = K;
    }
    break;

   case 3:
    {
      real32_T K;
      real32_T T4;
      real32_T T6;
      T4 = 7.2168782E-6F * rtu_U_beta;
      T6 = (-0.866025388F * rtu_U_alpha - rtu_U_beta / 2.0F) * 7.2168782E-6F;
      K = T4 + T6;
      if (K > 0.0001F) {
        T4 = T4 / K * 0.0001F;
        T6 = T6 / K * 0.0001F;
        K = 0.0F;
      } else {
        K = (0.0001F - K) / 2.0F;
      }

      K /= 2.0F;
      rty_Tabc[0] = K;
      rty_Tabc[1] = (T4 + T6) / 2.0F + K;
      rty_Tabc[2] = T6 / 2.0F + K;
    }
    break;

   case 4:
    {
      real32_T K;
      real32_T T4;
      real32_T T6;
      T6 = (-0.866025388F * rtu_U_alpha + rtu_U_beta / 2.0F) * 7.2168782E-6F;
      T4 = -7.2168782E-6F * rtu_U_beta;
      K = T6 + T4;
      if (K > 0.0001F) {
        T6 = T6 / K * 0.0001F;
        T4 = T4 / K * 0.0001F;
        K = 0.0F;
      } else {
        K = (0.0001F - K) / 2.0F;
      }

      K /= 2.0F;
      rty_Tabc[0] = K;
      rty_Tabc[1] = T6 / 2.0F + K;
      rty_Tabc[2] = (T6 + T4) / 2.0F + K;
    }
    break;

   case 5:
    {
      real32_T K;
      real32_T T4;
      real32_T T6;
      T4 = (-0.866025388F * rtu_U_alpha - rtu_U_beta / 2.0F) * 7.2168782E-6F;
      T6 = (0.866025388F * rtu_U_alpha - rtu_U_beta / 2.0F) * 7.2168782E-6F;
      K = T4 + T6;
      if (K > 0.0001F) {
        T4 = T4 / K * 0.0001F;
        T6 = T6 / K * 0.0001F;
        K = 0.0F;
      } else {
        K = (0.0001F - K) / 2.0F;
      }

      K /= 2.0F;
      rty_Tabc[0] = T6 / 2.0F + K;
      rty_Tabc[1] = K;
      rty_Tabc[2] = (T4 + T6) / 2.0F + K;
    }
    break;

   case 6:
    {
      real32_T K;
      real32_T T4;
      real32_T T6;
      T6 = -7.2168782E-6F * rtu_U_beta;
      T4 = (0.866025388F * rtu_U_alpha + rtu_U_beta / 2.0F) * 7.2168782E-6F;
      K = T6 + T4;
      if (K > 0.0001F) {
        T6 = T6 / K * 0.0001F;
        T4 = T4 / K * 0.0001F;
        K = 0.0F;
      } else {
        K = (0.0001F - K) / 2.0F;
      }

      K /= 2.0F;
      rty_Tabc[0] = (T6 + T4) / 2.0F + K;
      rty_Tabc[1] = K;
      rty_Tabc[2] = T6 / 2.0F + K;
    }
    break;

   default:
    rty_Tabc[0] = 2.5E-5F;
    rty_Tabc[1] = 2.5E-5F;
    rty_Tabc[2] = 2.5E-5F;
    break;
  }

  /* End of MATLAB Function: '<S5>/SVPWM_Dwell' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
