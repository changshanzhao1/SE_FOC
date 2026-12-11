/*
 * File: FV_Controler.h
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

#ifndef FV_Controler_h_
#define FV_Controler_h_
#ifndef FOC_VF_Deadtimefeed_COMMON_INCLUDES_
#define FOC_VF_Deadtimefeed_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                /* FOC_VF_Deadtimefeed_COMMON_INCLUDES_ */

#include "rtGetNaN.h"

/* Block signals for system '<Root>/FV_Controler' */
typedef struct {
  real32_T Merge;                      /* '<S8>/Merge' */
  real32_T ElectricalAngleIntegrator;  /* '<S7>/ElectricalAngleIntegrator' */
  real32_T PolePairs;                  /* '<S7>/PolePairs' */
  real32_T RpmToRadPerSec;             /* '<S7>/RpmToRadPerSec' */
  real32_T theta_e;                    /* '<S7>/WrapElectricalAngle' */
} B_FV_Controler_FOC_VF_Deadtim_T;

/* Block states (default storage) for system '<Root>/FV_Controler' */
typedef struct {
  real32_T ElectricalAngleIntegrator_DSTAT;/* '<S7>/ElectricalAngleIntegrator' */
} DW_FV_Controler_FOC_VF_Deadti_T;

/* Invariant block signals for system '<Root>/FV_Controler' */
typedef struct {
  const real32_T DataTypeConversion;   /* '<S3>/Data Type Conversion' */
} ConstB_FV_Controler_FOC_VF_De_T;

extern void FOC_VF_Deadtimefee_FV_Controler(real32_T rtu_Spd, real32_T *rty_Uq,
  real32_T *rty_sin_theta_e, real32_T *rty_cos_theta_e,
  B_FV_Controler_FOC_VF_Deadtim_T *localB, DW_FV_Controler_FOC_VF_Deadti_T
  *localDW);

#endif                                 /* FV_Controler_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
