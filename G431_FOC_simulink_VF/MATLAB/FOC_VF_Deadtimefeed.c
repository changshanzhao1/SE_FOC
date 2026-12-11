/*
 * File: FOC_VF_Deadtimefeed.c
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

#include "FOC_VF_Deadtimefeed.h"
#include "rtwtypes.h"
#include "FOC_VF_Deadtimefeed_private.h"
#include "FV_Controler.h"
#include "AntiPark.h"
#include "SVPWM.h"
#include <math.h>
#include "rt_nonfinite.h"

/* Exported block signals */
real32_T spd_ref;                      /* '<Root>/spd_ref' */
real32_T current_phase_a;              /* '<Root>/current_phase_a1' */
real32_T current_phase_b;              /* '<Root>/current_phase_b1' */
real32_T current_phase_c;              /* '<Root>/current_phase_c1' */
real32_T duty_abc[3];                  /* '<Root>/Data Type Conversion2'
                                        * 半周期占空比
                                        */

/* Block signals (default storage) */
B_FOC_VF_Deadtimefeed_T FOC_VF_Deadtimefeed_B;

/* Block states (default storage) */
DW_FOC_VF_Deadtimefeed_T FOC_VF_Deadtimefeed_DW;

/* Real-time model */
static RT_MODEL_FOC_VF_Deadtimefeed_T FOC_VF_Deadtimefeed_M_;
RT_MODEL_FOC_VF_Deadtimefeed_T *const FOC_VF_Deadtimefeed_M =
  &FOC_VF_Deadtimefeed_M_;
uint32_T plook_u32ff_evenc(real32_T u, real32_T bp0, real32_T bpSpace, uint32_T
  maxIndex, real32_T *fraction)
{
  uint32_T bpIndex;

  /* Prelookup - Index and Fraction
     Index Search method: 'even'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u <= bp0) {
    bpIndex = 0U;
    *fraction = 0.0F;
  } else {
    real32_T fbpIndex;
    real32_T invSpc;
    invSpc = 1.0F / bpSpace;
    fbpIndex = (u - bp0) * invSpc;
    if (fbpIndex < maxIndex) {
      bpIndex = (uint32_T)fbpIndex;
      *fraction = (u - ((real32_T)(uint32_T)fbpIndex * bpSpace + bp0)) * invSpc;
    } else {
      bpIndex = maxIndex - 1U;
      *fraction = 1.0F;
    }
  }

  return bpIndex;
}

real32_T intrp1d_fu32fl_pw(uint32_T bpIndex, real32_T frac, const real32_T
  table[])
{
  real32_T yL_0d0;

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'portable wrapping'
   */
  yL_0d0 = table[bpIndex];
  return (table[bpIndex + 1U] - yL_0d0) * frac + yL_0d0;
}

/* System initialize for atomic system: '<Root>/Deadtime_Conpension' */
void FOC_VF_Deadtime_Conpension_Init(DW_Deadtime_Conpension_FOC_VF_T *localDW)
{
  /* SystemInitialize for MATLAB Function: '<S2>/PredictSectorComp' */
  localDW->dir_a = 1.0F;
  localDW->dir_b = -1.0F;
  localDW->dir_c = -1.0F;
}

/* Output and update for atomic system: '<Root>/Deadtime_Conpension' */
void FOC_VF_Dead_Deadtime_Conpension(real32_T rtu_U_aplha_in, real32_T
  rtu_U_beta_in, real32_T rtu_ia, real32_T rtu_ib, real32_T rtu_ic, real32_T
  *rty_U_alpha_out, real32_T *rty_U_beta_out, DW_Deadtime_Conpension_FOC_VF_T
  *localDW)
{
  real32_T ialpha;
  real32_T ib_pred;
  real32_T ic_pred;

  /* MATLAB Function: '<S2>/PredictSectorComp' */
  ib_pred = (-0.5F * rtu_U_aplha_in + 0.866025388F * rtu_U_beta_in) *
    0.719981432F + 0.847363949F * rtu_ib;
  ic_pred = (-0.5F * rtu_U_aplha_in - 0.866025388F * rtu_U_beta_in) *
    0.719981432F + 0.847363949F * rtu_ic;
  ialpha = ((0.847363949F * rtu_ia + 0.719981432F * rtu_U_aplha_in) - (ib_pred +
             ic_pred) * 0.5F) * 0.666666687F;
  ib_pred = (ib_pred - ic_pred) * 0.577350259F;
  if (ialpha * ialpha + ib_pred * ib_pred >= 0.0004F) {
    if (ialpha >= 0.0F) {
      if (ib_pred >= 0.0F) {
        if (ib_pred < 0.577350259F * ialpha) {
          localDW->dir_a = 1.0F;
          localDW->dir_b = -1.0F;
          localDW->dir_c = -1.0F;
        } else {
          localDW->dir_a = 1.0F;
          localDW->dir_b = 1.0F;
          localDW->dir_c = -1.0F;
        }
      } else if (ib_pred < -0.577350259F * ialpha) {
        localDW->dir_a = 1.0F;
        localDW->dir_b = -1.0F;
        localDW->dir_c = 1.0F;
      } else {
        localDW->dir_a = 1.0F;
        localDW->dir_b = -1.0F;
        localDW->dir_c = -1.0F;
      }
    } else if (ib_pred >= 0.0F) {
      if (ib_pred >= -0.577350259F * ialpha) {
        localDW->dir_a = -1.0F;
        localDW->dir_b = 1.0F;
        localDW->dir_c = -1.0F;
      } else {
        localDW->dir_a = -1.0F;
        localDW->dir_b = 1.0F;
        localDW->dir_c = 1.0F;
      }
    } else if (ib_pred >= 0.577350259F * ialpha) {
      localDW->dir_a = -1.0F;
      localDW->dir_b = 1.0F;
      localDW->dir_c = 1.0F;
    } else {
      localDW->dir_a = -1.0F;
      localDW->dir_b = -1.0F;
      localDW->dir_c = 1.0F;
    }
  }

  ialpha = 0.14112F * localDW->dir_b;
  ib_pred = 0.14112F * localDW->dir_c;
  *rty_U_alpha_out = (0.14112F * localDW->dir_a - (ialpha + ib_pred) * 0.5F) *
    0.666666687F + rtu_U_aplha_in;
  *rty_U_beta_out = (ialpha - ib_pred) * 0.577350259F + rtu_U_beta_in;

  /* End of MATLAB Function: '<S2>/PredictSectorComp' */
}

/* Model step function */
void FOC_VF_Deadtimefeed_step(void)
{
  real_T cosOut;
  real_T sinOut;
  real32_T Gain_c;
  real32_T Tabc;

  /* Outputs for Atomic SubSystem: '<Root>/FV_Controler' */
  /* Inport: '<Root>/spd_ref' */
  FOC_VF_Deadtimefee_FV_Controler(spd_ref,
    &FOC_VF_Deadtimefeed_B.DataTypeConversion1, &FOC_VF_Deadtimefeed_B.sin_c,
    &FOC_VF_Deadtimefeed_B.cos_h, &FOC_VF_Deadtimefeed_B.FV_Controler,
    &FOC_VF_Deadtimefeed_DW.FV_Controler);

  /* End of Outputs for SubSystem: '<Root>/FV_Controler' */

  /* Outputs for Atomic SubSystem: '<Root>/AntiPark' */
  FOC_VF_Deadtimefeed_AntiPark
    (FOC_VF_Deadtimefeed_ConstB.FV_Controler.DataTypeConversion,
     FOC_VF_Deadtimefeed_B.DataTypeConversion1, FOC_VF_Deadtimefeed_B.sin_c,
     FOC_VF_Deadtimefeed_B.cos_h, &FOC_VF_Deadtimefeed_B.Subtract_n,
     &FOC_VF_Deadtimefeed_B.Add_h, &FOC_VF_Deadtimefeed_B.AntiPark);

  /* End of Outputs for SubSystem: '<Root>/AntiPark' */

  /* Outputs for Atomic SubSystem: '<Root>/Deadtime_Conpension' */
  /* Inport: '<Root>/current_phase_a1' incorporates:
   *  Inport: '<Root>/current_phase_b1'
   *  Inport: '<Root>/current_phase_c1'
   */
  FOC_VF_Dead_Deadtime_Conpension(FOC_VF_Deadtimefeed_B.Subtract_n,
    FOC_VF_Deadtimefeed_B.Add_h, current_phase_a, current_phase_b,
    current_phase_c, &FOC_VF_Deadtimefeed_B.U_alpha_out,
    &FOC_VF_Deadtimefeed_B.U_beta_out,
    &FOC_VF_Deadtimefeed_DW.Deadtime_Conpension);

  /* End of Outputs for SubSystem: '<Root>/Deadtime_Conpension' */

  /* Outputs for Atomic SubSystem: '<Root>/SVPWM' */
  FOC_VF_Deadtimefeed_SVPWM(FOC_VF_Deadtimefeed_B.U_alpha_out,
    FOC_VF_Deadtimefeed_B.U_beta_out, FOC_VF_Deadtimefeed_B.Tabc,
    &FOC_VF_Deadtimefeed_B.sector);

  /* End of Outputs for SubSystem: '<Root>/SVPWM' */

  /* Gain: '<Root>/Gain' */
  Tabc = FOC_VF_Deadtimefeed_B.Tabc[0];

  /* Gain: '<Root>/Gain' */
  Gain_c = 20000.0F * Tabc;
  FOC_VF_Deadtimefeed_B.Gain_c[0] = Gain_c;

  /* DataTypeConversion: '<Root>/Data Type Conversion2' */
  duty_abc[0] = Gain_c;

  /* Product: '<S18>/Divide' */
  FOC_VF_Deadtimefeed_B.Divide_m[0] = Tabc / FOC_VF_Deadtimefeed_ConstB.Gain;

  /* Saturate: '<S16>/Saturation2' */
  Tabc = FOC_VF_Deadtimefeed_B.Divide_m[0];
  if (Tabc > 1.0F) {
    Tabc = 1.0F;
  } else if (Tabc < 0.0F) {
    Tabc = 0.0F;
  }

  /* Saturate: '<S16>/Saturation2' */
  FOC_VF_Deadtimefeed_B.Saturation2[0] = Tabc;

  /* Gain: '<Root>/Gain' */
  Tabc = FOC_VF_Deadtimefeed_B.Tabc[1];

  /* Gain: '<Root>/Gain' */
  Gain_c = 20000.0F * Tabc;
  FOC_VF_Deadtimefeed_B.Gain_c[1] = Gain_c;

  /* DataTypeConversion: '<Root>/Data Type Conversion2' */
  duty_abc[1] = Gain_c;

  /* Product: '<S18>/Divide' */
  FOC_VF_Deadtimefeed_B.Divide_m[1] = Tabc / FOC_VF_Deadtimefeed_ConstB.Gain;

  /* Saturate: '<S16>/Saturation2' */
  Tabc = FOC_VF_Deadtimefeed_B.Divide_m[1];
  if (Tabc > 1.0F) {
    Tabc = 1.0F;
  } else if (Tabc < 0.0F) {
    Tabc = 0.0F;
  }

  /* Saturate: '<S16>/Saturation2' */
  FOC_VF_Deadtimefeed_B.Saturation2[1] = Tabc;

  /* Gain: '<Root>/Gain' */
  Tabc = FOC_VF_Deadtimefeed_B.Tabc[2];

  /* Gain: '<Root>/Gain' */
  Gain_c = 20000.0F * Tabc;
  FOC_VF_Deadtimefeed_B.Gain_c[2] = Gain_c;

  /* DataTypeConversion: '<Root>/Data Type Conversion2' */
  duty_abc[2] = Gain_c;

  /* Product: '<S18>/Divide' */
  FOC_VF_Deadtimefeed_B.Divide_m[2] = Tabc / FOC_VF_Deadtimefeed_ConstB.Gain;

  /* Saturate: '<S16>/Saturation2' */
  Tabc = FOC_VF_Deadtimefeed_B.Divide_m[2];
  if (Tabc > 1.0F) {
    Tabc = 1.0F;
  } else if (Tabc < 0.0F) {
    Tabc = 0.0F;
  }

  /* Saturate: '<S16>/Saturation2' */
  FOC_VF_Deadtimefeed_B.Saturation2[2] = Tabc;

  /* Sum: '<S16>/Sum' */
  FOC_VF_Deadtimefeed_B.Sum = (FOC_VF_Deadtimefeed_B.Saturation2[1] +
    FOC_VF_Deadtimefeed_B.Saturation2[2]) + FOC_VF_Deadtimefeed_B.Saturation2[0];

  /* Gain: '<S16>/Gain' */
  FOC_VF_Deadtimefeed_B.Gain_a = 0.333333343F * FOC_VF_Deadtimefeed_B.Sum;

  /* Sum: '<S16>/Sum1' */
  FOC_VF_Deadtimefeed_B.Sum1_k = FOC_VF_Deadtimefeed_B.Saturation2[0] -
    FOC_VF_Deadtimefeed_B.Gain_a;

  /* Sum: '<S16>/Sum2' */
  FOC_VF_Deadtimefeed_B.Sum2 = FOC_VF_Deadtimefeed_B.Saturation2[1] -
    FOC_VF_Deadtimefeed_B.Gain_a;

  /* Sum: '<S16>/Sum3' */
  FOC_VF_Deadtimefeed_B.Sum3 = FOC_VF_Deadtimefeed_B.Saturation2[2] -
    FOC_VF_Deadtimefeed_B.Gain_a;

  /* Product: '<S16>/Product' */
  FOC_VF_Deadtimefeed_B.Product_l[0] = FOC_VF_Deadtimefeed_B.Sum1_k *
    FOC_VF_Deadtimefeed_ConstB.Switch;
  FOC_VF_Deadtimefeed_B.Product_l[1] = FOC_VF_Deadtimefeed_B.Sum2 *
    FOC_VF_Deadtimefeed_ConstB.Switch;
  FOC_VF_Deadtimefeed_B.Product_l[2] = FOC_VF_Deadtimefeed_B.Sum3 *
    FOC_VF_Deadtimefeed_ConstB.Switch;

  /* DiscreteIntegrator: '<S39>/Discrete-Time Integrator3' */
  if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_IC_LOAD != 0) {
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE =
      FOC_VF_Deadtimefeed_ConstB.IndexVector_d;
    if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE > 1.0E+7) {
      FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE = 1.0E+7;
    } else if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE < -1.0E+7)
    {
      FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE = -1.0E+7;
    }
  }

  /* DiscreteIntegrator: '<S39>/Discrete-Time Integrator3' */
  FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3 =
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE;

  /* UnitDelay: '<S24>/Unit Delay' */
  FOC_VF_Deadtimefeed_B.UnitDelay = FOC_VF_Deadtimefeed_DW.UnitDelay_DSTATE;

  /* RelationalOperator: '<S26>/Compare' incorporates:
   *  Constant: '<S26>/Constant'
   */
  FOC_VF_Deadtimefeed_B.Compare = (FOC_VF_Deadtimefeed_B.UnitDelay >=
    -3.1415926535897931);

  /* Switch: '<S24>/Switch1' */
  if (FOC_VF_Deadtimefeed_B.Compare) {
    /* RelationalOperator: '<S25>/Compare' incorporates:
     *  Constant: '<S25>/Constant'
     */
    FOC_VF_Deadtimefeed_B.Compare_e = (FOC_VF_Deadtimefeed_B.UnitDelay <=
      3.1415926535897931);

    /* Switch: '<S24>/Switch' */
    if (FOC_VF_Deadtimefeed_B.Compare_e) {
      /* Switch: '<S24>/Switch' */
      FOC_VF_Deadtimefeed_B.Switch = FOC_VF_Deadtimefeed_B.UnitDelay;
    } else {
      /* Sum: '<S24>/Subtract' incorporates:
       *  Constant: '<S24>/Constant3'
       */
      FOC_VF_Deadtimefeed_B.Subtract = FOC_VF_Deadtimefeed_B.UnitDelay -
        6.2831854820251465;

      /* Switch: '<S24>/Switch' */
      FOC_VF_Deadtimefeed_B.Switch = FOC_VF_Deadtimefeed_B.Subtract;
    }

    /* End of Switch: '<S24>/Switch' */

    /* Switch: '<S24>/Switch1' */
    FOC_VF_Deadtimefeed_B.Switch1 = FOC_VF_Deadtimefeed_B.Switch;
  } else {
    /* Sum: '<S24>/Add1' incorporates:
     *  Constant: '<S24>/Constant1'
     */
    FOC_VF_Deadtimefeed_B.Add1_k = FOC_VF_Deadtimefeed_B.UnitDelay +
      6.2831854820251465;

    /* Switch: '<S24>/Switch1' */
    FOC_VF_Deadtimefeed_B.Switch1 = FOC_VF_Deadtimefeed_B.Add1_k;
  }

  /* End of Switch: '<S24>/Switch1' */

  /* Gain: '<S21>/Gain4' */
  FOC_VF_Deadtimefeed_B.Gain4 = 7.0 * FOC_VF_Deadtimefeed_B.Switch1;

  /* Trigonometry: '<S23>/sine_cosine' */
  cosOut = FOC_VF_Deadtimefeed_B.Gain4;
  sinOut = sin(cosOut);
  cosOut = cos(cosOut);

  /* Trigonometry: '<S23>/sine_cosine' */
  FOC_VF_Deadtimefeed_B.sine_cosine_o1 = sinOut;

  /* Trigonometry: '<S23>/sine_cosine' */
  FOC_VF_Deadtimefeed_B.sine_cosine_o2 = cosOut;

  /* Product: '<S34>/Product2' */
  FOC_VF_Deadtimefeed_B.Product2 = FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3
    * FOC_VF_Deadtimefeed_B.sine_cosine_o2;

  /* DiscreteIntegrator: '<S40>/Discrete-Time Integrator3' */
  if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_IC_LO_k != 0) {
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p =
      FOC_VF_Deadtimefeed_ConstB.IndexVector_o;
    if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p > 1.0E+7) {
      FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p = 1.0E+7;
    } else if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p < -1.0E+7)
    {
      FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p = -1.0E+7;
    }
  }

  /* DiscreteIntegrator: '<S40>/Discrete-Time Integrator3' */
  FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3_o =
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p;

  /* Product: '<S34>/Product3' */
  FOC_VF_Deadtimefeed_B.Product3 =
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3_o *
    FOC_VF_Deadtimefeed_B.sine_cosine_o1;

  /* Sum: '<S34>/Add1' */
  FOC_VF_Deadtimefeed_B.Add1 = FOC_VF_Deadtimefeed_B.Product2 -
    FOC_VF_Deadtimefeed_B.Product3;

  /* SignalConversion generated from: '<S20>/Vector Concatenate' incorporates:
   *  Concatenate: '<S20>/Vector Concatenate'
   */
  FOC_VF_Deadtimefeed_B.VectorConcatenate[0] = FOC_VF_Deadtimefeed_B.Add1;

  /* DiscreteIntegrator: '<S21>/Discrete-Time Integrator' */
  FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator =
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator_DSTATE;

  /* Product: '<S35>/Product' */
  FOC_VF_Deadtimefeed_B.Product = FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3 *
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3_o;

  /* Product: '<S38>/Product' */
  FOC_VF_Deadtimefeed_B.Product_b = FOC_VF_Deadtimefeed_B.Product *
    FOC_VF_Deadtimefeed_ConstB.Add;

  /* Gain: '<S35>/Gain1' */
  FOC_VF_Deadtimefeed_B.Gain1 = 0.0047257 *
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3_o;

  /* Sum: '<S35>/Add' */
  FOC_VF_Deadtimefeed_B.Add = FOC_VF_Deadtimefeed_B.Product_b +
    FOC_VF_Deadtimefeed_B.Gain1;

  /* Gain: '<S35>/Gain2' */
  FOC_VF_Deadtimefeed_B.Gain2 = 10.5 * FOC_VF_Deadtimefeed_B.Add;

  /* Product: '<S21>/Divide2' */
  FOC_VF_Deadtimefeed_B.Divide2 = FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator *
    FOC_VF_Deadtimefeed_ConstB.IndexVector2_j;

  /* Signum: '<S21>/Sign' */
  cosOut = FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator;
  if (rtIsNaN(cosOut)) {
    /* Signum: '<S21>/Sign' */
    FOC_VF_Deadtimefeed_B.Sign = (rtNaN);
  } else if (cosOut < 0.0) {
    /* Signum: '<S21>/Sign' */
    FOC_VF_Deadtimefeed_B.Sign = -1.0;
  } else {
    /* Signum: '<S21>/Sign' */
    FOC_VF_Deadtimefeed_B.Sign = (cosOut > 0.0);
  }

  /* End of Signum: '<S21>/Sign' */

  /* Product: '<S21>/Divide1' */
  FOC_VF_Deadtimefeed_B.Divide1 = FOC_VF_Deadtimefeed_ConstB.IndexVector1_b *
    FOC_VF_Deadtimefeed_B.Sign;

  /* Sum: '<S21>/Sum1' */
  FOC_VF_Deadtimefeed_B.Sum1 = (FOC_VF_Deadtimefeed_B.Gain2 -
    FOC_VF_Deadtimefeed_B.Divide2) - FOC_VF_Deadtimefeed_B.Divide1;

  /* Product: '<S21>/Divide' */
  FOC_VF_Deadtimefeed_B.Divide = FOC_VF_Deadtimefeed_B.Sum1 /
    FOC_VF_Deadtimefeed_ConstB.IndexVector_e;

  /* Gain: '<S21>/Gain' */
  FOC_VF_Deadtimefeed_B.Gain = 7.0 *
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator;

  /* Gain: '<S24>/Gain1' */
  FOC_VF_Deadtimefeed_B.Gain1_p = 0.0001 *
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator;

  /* Sum: '<S24>/Add' */
  FOC_VF_Deadtimefeed_B.Add_b = FOC_VF_Deadtimefeed_B.Gain1_p +
    FOC_VF_Deadtimefeed_B.Switch1;

  /* Gain: '<S32>/Gain' */
  FOC_VF_Deadtimefeed_B.Gain_n = 0.666666687F * FOC_VF_Deadtimefeed_B.Product_l
    [0];

  /* Gain: '<S32>/Gain1' */
  FOC_VF_Deadtimefeed_B.Gain1_g = -0.333333343F *
    FOC_VF_Deadtimefeed_B.Product_l[1];

  /* Gain: '<S32>/Gain4' */
  FOC_VF_Deadtimefeed_B.Gain4_i = -0.333333343F *
    FOC_VF_Deadtimefeed_B.Product_l[2];

  /* Sum: '<S32>/Add' */
  FOC_VF_Deadtimefeed_B.Add_g = (FOC_VF_Deadtimefeed_B.Gain_n +
    FOC_VF_Deadtimefeed_B.Gain1_g) + FOC_VF_Deadtimefeed_B.Gain4_i;

  /* Gain: '<S32>/Gain2' */
  FOC_VF_Deadtimefeed_B.Gain2_g = 0.577350259F *
    FOC_VF_Deadtimefeed_B.Product_l[1];

  /* Gain: '<S32>/Gain3' */
  FOC_VF_Deadtimefeed_B.Gain3_n = -0.577350259F *
    FOC_VF_Deadtimefeed_B.Product_l[2];

  /* Sum: '<S32>/Add1' */
  FOC_VF_Deadtimefeed_B.Add1_b = FOC_VF_Deadtimefeed_B.Gain2_g +
    FOC_VF_Deadtimefeed_B.Gain3_n;

  /* Gain: '<S33>/Gain1' */
  FOC_VF_Deadtimefeed_B.Gain1_n = -0.5 * FOC_VF_Deadtimefeed_B.Add1;

  /* Gain: '<S33>/Gain2' */
  FOC_VF_Deadtimefeed_B.Gain2_j = -0.5 * FOC_VF_Deadtimefeed_B.Add1;

  /* Product: '<S34>/Product' */
  FOC_VF_Deadtimefeed_B.Product_k =
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3 *
    FOC_VF_Deadtimefeed_B.sine_cosine_o1;

  /* Product: '<S34>/Product1' */
  FOC_VF_Deadtimefeed_B.Product1 =
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3_o *
    FOC_VF_Deadtimefeed_B.sine_cosine_o2;

  /* Sum: '<S34>/Add' */
  FOC_VF_Deadtimefeed_B.Add_e = FOC_VF_Deadtimefeed_B.Product_k +
    FOC_VF_Deadtimefeed_B.Product1;

  /* Gain: '<S33>/Gain3' */
  FOC_VF_Deadtimefeed_B.Gain3 = 0.8660254037844386 * FOC_VF_Deadtimefeed_B.Add_e;

  /* Gain: '<S33>/Gain4' */
  FOC_VF_Deadtimefeed_B.Gain4_l = -0.8660254037844386 *
    FOC_VF_Deadtimefeed_B.Add_e;

  /* Sum: '<S33>/Subtract1' incorporates:
   *  Concatenate: '<S20>/Vector Concatenate'
   */
  FOC_VF_Deadtimefeed_B.VectorConcatenate[1] = FOC_VF_Deadtimefeed_B.Gain2_j +
    FOC_VF_Deadtimefeed_B.Gain3;

  /* Sum: '<S33>/Subtract2' incorporates:
   *  Concatenate: '<S20>/Vector Concatenate'
   */
  FOC_VF_Deadtimefeed_B.VectorConcatenate[2] = FOC_VF_Deadtimefeed_B.Gain1_n +
    FOC_VF_Deadtimefeed_B.Gain4_l;

  /* Product: '<S37>/Product2' */
  FOC_VF_Deadtimefeed_B.Product2_k = FOC_VF_Deadtimefeed_B.Add_g *
    FOC_VF_Deadtimefeed_B.sine_cosine_o2;

  /* Product: '<S37>/Product3' */
  FOC_VF_Deadtimefeed_B.Product3_p = FOC_VF_Deadtimefeed_B.Add1_b *
    FOC_VF_Deadtimefeed_B.sine_cosine_o1;

  /* Sum: '<S37>/Add1' */
  FOC_VF_Deadtimefeed_B.Add1_l = FOC_VF_Deadtimefeed_B.Product2_k +
    FOC_VF_Deadtimefeed_B.Product3_p;

  /* Product: '<S41>/Product' */
  FOC_VF_Deadtimefeed_B.Product_p = FOC_VF_Deadtimefeed_B.Add1_l /
    FOC_VF_Deadtimefeed_ConstB.IndexVector_c;

  /* Product: '<S39>/Product' */
  FOC_VF_Deadtimefeed_B.Product_c = FOC_VF_Deadtimefeed_B.Gain *
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3_o;

  /* Product: '<S42>/Product' */
  FOC_VF_Deadtimefeed_B.Product_j = FOC_VF_Deadtimefeed_B.Product_c *
    FOC_VF_Deadtimefeed_ConstB.IndexVector_n /
    FOC_VF_Deadtimefeed_ConstB.IndexVector2;

  /* Product: '<S43>/Product' */
  FOC_VF_Deadtimefeed_B.Product_f =
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3 * 0.21199999749660492 /
    FOC_VF_Deadtimefeed_ConstB.IndexVector_m;

  /* Sum: '<S39>/Add' */
  FOC_VF_Deadtimefeed_B.Add_c = (FOC_VF_Deadtimefeed_B.Product_p +
    FOC_VF_Deadtimefeed_B.Product_j) - FOC_VF_Deadtimefeed_B.Product_f;

  /* Product: '<S37>/Product' */
  FOC_VF_Deadtimefeed_B.Product_ff = FOC_VF_Deadtimefeed_B.Add_g *
    FOC_VF_Deadtimefeed_B.sine_cosine_o1;

  /* Product: '<S37>/Product1' */
  FOC_VF_Deadtimefeed_B.Product1_o = FOC_VF_Deadtimefeed_B.Add1_b *
    FOC_VF_Deadtimefeed_B.sine_cosine_o2;

  /* Sum: '<S37>/Add' */
  FOC_VF_Deadtimefeed_B.Add_j = FOC_VF_Deadtimefeed_B.Product1_o -
    FOC_VF_Deadtimefeed_B.Product_ff;

  /* Product: '<S44>/Product' */
  FOC_VF_Deadtimefeed_B.Product_e = FOC_VF_Deadtimefeed_B.Add_j /
    FOC_VF_Deadtimefeed_ConstB.IndexVector_oe;

  /* Product: '<S40>/Product' */
  FOC_VF_Deadtimefeed_B.Product_d =
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3 * FOC_VF_Deadtimefeed_B.Gain;

  /* Product: '<S45>/Product' */
  FOC_VF_Deadtimefeed_B.Product_j0 = FOC_VF_Deadtimefeed_B.Product_d *
    FOC_VF_Deadtimefeed_ConstB.IndexVector_f /
    FOC_VF_Deadtimefeed_ConstB.IndexVector1_g;

  /* Product: '<S46>/Product' incorporates:
   *  Constant: '<S46>/Constant'
   */
  FOC_VF_Deadtimefeed_B.Product_g = FOC_VF_Deadtimefeed_B.Gain * 0.0047257 /
    FOC_VF_Deadtimefeed_ConstB.IndexVector_oo;

  /* Product: '<S47>/Product' */
  FOC_VF_Deadtimefeed_B.Product_h =
    FOC_VF_Deadtimefeed_B.DiscreteTimeIntegrator3_o * 0.21199999749660492 /
    FOC_VF_Deadtimefeed_ConstB.IndexVector_di;

  /* Sum: '<S40>/Add' */
  FOC_VF_Deadtimefeed_B.Add_d = ((FOC_VF_Deadtimefeed_B.Product_e -
    FOC_VF_Deadtimefeed_B.Product_j0) - FOC_VF_Deadtimefeed_B.Product_g) -
    FOC_VF_Deadtimefeed_B.Product_h;

  /* Update for DiscreteIntegrator: '<S39>/Discrete-Time Integrator3' */
  FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_IC_LOAD = 0U;
  FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE += 0.0001 *
    FOC_VF_Deadtimefeed_B.Add_c;
  if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE > 1.0E+7) {
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE = 1.0E+7;
  } else if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE < -1.0E+7) {
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTATE = -1.0E+7;
  }

  /* End of Update for DiscreteIntegrator: '<S39>/Discrete-Time Integrator3' */

  /* Update for UnitDelay: '<S24>/Unit Delay' */
  FOC_VF_Deadtimefeed_DW.UnitDelay_DSTATE = FOC_VF_Deadtimefeed_B.Add_b;

  /* Update for DiscreteIntegrator: '<S40>/Discrete-Time Integrator3' */
  FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_IC_LO_k = 0U;
  FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p += 0.0001 *
    FOC_VF_Deadtimefeed_B.Add_d;
  if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p > 1.0E+7) {
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p = 1.0E+7;
  } else if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p < -1.0E+7) {
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_DSTAT_p = -1.0E+7;
  }

  /* End of Update for DiscreteIntegrator: '<S40>/Discrete-Time Integrator3' */

  /* Update for DiscreteIntegrator: '<S21>/Discrete-Time Integrator' */
  FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator_DSTATE += 0.0001 *
    FOC_VF_Deadtimefeed_B.Divide;
  if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator_DSTATE > 1.0E+7) {
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator_DSTATE = 1.0E+7;
  } else if (FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator_DSTATE < -1.0E+7) {
    FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator_DSTATE = -1.0E+7;
  }

  /* End of Update for DiscreteIntegrator: '<S21>/Discrete-Time Integrator' */
}

/* Model initialize function */
void FOC_VF_Deadtimefeed_initialize(void)
{
  /* Registration code */

  /* external inputs */
  spd_ref = 50.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S39>/Discrete-Time Integrator3' */
  FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_IC_LOAD = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S40>/Discrete-Time Integrator3' */
  FOC_VF_Deadtimefeed_DW.DiscreteTimeIntegrator3_IC_LO_k = 1U;

  /* SystemInitialize for Atomic SubSystem: '<Root>/Deadtime_Conpension' */
  FOC_VF_Deadtime_Conpension_Init(&FOC_VF_Deadtimefeed_DW.Deadtime_Conpension);

  /* End of SystemInitialize for SubSystem: '<Root>/Deadtime_Conpension' */
}

/* Model terminate function */
void FOC_VF_Deadtimefeed_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
