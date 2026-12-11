/*
 * File: FV_Controler.c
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
#include "FV_Controler.h"
#include "rt_nonfinite.h"
#include <math.h>
#include "FOC_VF_Deadtimefeed_private.h"

/* Output and update for atomic system: '<Root>/FV_Controler' */
void FOC_VF_Deadtimefee_FV_Controler(real32_T rtu_Spd, real32_T *rty_Uq,
  real32_T *rty_sin_theta_e, real32_T *rty_cos_theta_e,
  B_FV_Controler_FOC_VF_Deadtim_T *localB, DW_FV_Controler_FOC_VF_Deadti_T
  *localDW)
{
  int32_T i;
  real32_T tableData[16];
  real32_T frac;
  real32_T q;
  real32_T uVarTmp;
  uint32_T bpIdx;
  boolean_T rEQ0;
  static const real32_T tableData_c[16] = { 0.0F, 0.104528464F, 0.207911685F,
    0.309017F, 0.406736642F, 0.5F, 0.587785244F, 0.669130623F, 0.74314481F,
    0.809017F, 0.866025388F, 0.91354543F, 0.95105654F, 0.978147626F,
    0.994521916F, 1.0F };

  /* If: '<S8>/If' */
  if (rtu_Spd <= 100.0F) {
    /* Outputs for IfAction SubSystem: '<S8>/If Action Subsystem' incorporates:
     *  ActionPort: '<S10>/Action Port'
     */
    /* Merge: '<S8>/Merge' incorporates:
     *  Constant: '<S10>/Constant'
     *  SignalConversion generated from: '<S10>/Uq'
     */
    localB->Merge = 1.0F;

    /* End of Outputs for SubSystem: '<S8>/If Action Subsystem' */
  } else if (rtu_Spd <= 200.0F) {
    /* Outputs for IfAction SubSystem: '<S8>/If Action Subsystem1' incorporates:
     *  ActionPort: '<S11>/Action Port'
     */
    /* Merge: '<S8>/Merge' incorporates:
     *  Constant: '<S11>/Constant'
     *  SignalConversion generated from: '<S11>/Uq'
     */
    localB->Merge = 1.4F;

    /* End of Outputs for SubSystem: '<S8>/If Action Subsystem1' */
  } else if (rtu_Spd <= 300.0F) {
    /* Outputs for IfAction SubSystem: '<S8>/If Action Subsystem2' incorporates:
     *  ActionPort: '<S12>/Action Port'
     */
    /* Merge: '<S8>/Merge' incorporates:
     *  Constant: '<S12>/Constant'
     *  SignalConversion generated from: '<S12>/Uq'
     */
    localB->Merge = 1.9F;

    /* End of Outputs for SubSystem: '<S8>/If Action Subsystem2' */
  } else if (rtu_Spd <= 400.0F) {
    /* Outputs for IfAction SubSystem: '<S8>/If Action Subsystem3' incorporates:
     *  ActionPort: '<S13>/Action Port'
     */
    /* Merge: '<S8>/Merge' incorporates:
     *  Constant: '<S13>/Constant'
     *  SignalConversion generated from: '<S13>/Uq'
     */
    localB->Merge = 2.9F;

    /* End of Outputs for SubSystem: '<S8>/If Action Subsystem3' */
  } else if (rtu_Spd <= 500.0F) {
    /* Outputs for IfAction SubSystem: '<S8>/If Action Subsystem4' incorporates:
     *  ActionPort: '<S14>/Action Port'
     */
    /* Merge: '<S8>/Merge' incorporates:
     *  Constant: '<S14>/Constant'
     *  SignalConversion generated from: '<S14>/Uq'
     */
    localB->Merge = 1.2F;

    /* End of Outputs for SubSystem: '<S8>/If Action Subsystem4' */
  } else {
    /* Outputs for IfAction SubSystem: '<S8>/If Action Subsystem5' incorporates:
     *  ActionPort: '<S15>/Action Port'
     */
    /* Merge: '<S8>/Merge' incorporates:
     *  Constant: '<S15>/Constant'
     *  SignalConversion generated from: '<S15>/Uq'
     */
    localB->Merge = 1.5F;

    /* End of Outputs for SubSystem: '<S8>/If Action Subsystem5' */
  }

  /* End of If: '<S8>/If' */

  /* DataTypeConversion: '<S3>/Data Type Conversion1' */
  *rty_Uq = localB->Merge;

  /* DiscreteIntegrator: '<S7>/ElectricalAngleIntegrator' */
  localB->ElectricalAngleIntegrator = localDW->ElectricalAngleIntegrator_DSTAT;

  /* MATLAB Function: '<S7>/WrapElectricalAngle' */
  if (rtIsNaNF(localB->ElectricalAngleIntegrator + 3.14159274F)) {
    uVarTmp = (rtNaNF);
  } else if (rtIsInfF(localB->ElectricalAngleIntegrator + 3.14159274F)) {
    uVarTmp = (rtNaNF);
  } else if (localB->ElectricalAngleIntegrator + 3.14159274F == 0.0F) {
    uVarTmp = 0.0F;
  } else {
    uVarTmp = fmodf(localB->ElectricalAngleIntegrator + 3.14159274F, 6.28318548F);
    rEQ0 = (uVarTmp == 0.0F);
    if (!rEQ0) {
      q = fabsf((localB->ElectricalAngleIntegrator + 3.14159274F) / 6.28318548F);
      rEQ0 = !(fabsf(q - floorf(q + 0.5F)) > 1.1920929E-7F * q);
    }

    if (rEQ0) {
      uVarTmp = 0.0F;
    } else if (uVarTmp < 0.0F) {
      uVarTmp += 6.28318548F;
    }
  }

  localB->theta_e = uVarTmp - 3.14159274F;

  /* End of MATLAB Function: '<S7>/WrapElectricalAngle' */

  /* Trigonometry: '<S3>/Sin' incorporates:
   *  Trigonometry: '<S3>/cos'
   */
  uVarTmp = localB->theta_e;
  q = uVarTmp / 6.28318548F;
  uVarTmp = q;
  if (uVarTmp < 0.0F) {
    uVarTmp++;
  }

  if (uVarTmp > 0.5F) {
    uVarTmp -= 0.5F;
    rEQ0 = true;
  } else {
    rEQ0 = false;
  }

  if (uVarTmp > 0.25F) {
    uVarTmp = 0.5F - uVarTmp;
  }

  for (i = 0; i < 16; i++) {
    tableData[i] = tableData_c[i];
  }

  bpIdx = plook_u32ff_evenc(uVarTmp, 0.0F, 0.0166666675F, 15U, &frac);
  uVarTmp = intrp1d_fu32fl_pw(bpIdx, frac, tableData);
  if (rEQ0) {
    uVarTmp = -uVarTmp;
  }

  *rty_sin_theta_e = uVarTmp;

  /* End of Trigonometry: '<S3>/Sin' */

  /* Gain: '<S7>/PolePairs' */
  localB->PolePairs = 7.0F * rtu_Spd;

  /* Gain: '<S7>/RpmToRadPerSec' */
  localB->RpmToRadPerSec = 0.104719758F * localB->PolePairs;

  /* Trigonometry: '<S3>/cos' */
  uVarTmp = q;
  if (uVarTmp < 0.0F) {
    uVarTmp++;
  }

  uVarTmp += 0.25F;
  if (uVarTmp >= 1.0F) {
    uVarTmp--;
  }

  if (uVarTmp > 0.5F) {
    uVarTmp -= 0.5F;
    rEQ0 = true;
  } else {
    rEQ0 = false;
  }

  if (uVarTmp > 0.25F) {
    uVarTmp = 0.5F - uVarTmp;
  }

  for (i = 0; i < 16; i++) {
    tableData[i] = tableData_c[i];
  }

  bpIdx = plook_u32ff_evenc(uVarTmp, 0.0F, 0.0166666675F, 15U, &frac);
  uVarTmp = intrp1d_fu32fl_pw(bpIdx, frac, tableData);
  if (rEQ0) {
    uVarTmp = -uVarTmp;
  }

  *rty_cos_theta_e = uVarTmp;

  /* Update for DiscreteIntegrator: '<S7>/ElectricalAngleIntegrator' */
  localDW->ElectricalAngleIntegrator_DSTAT += 0.0001F * localB->RpmToRadPerSec;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
