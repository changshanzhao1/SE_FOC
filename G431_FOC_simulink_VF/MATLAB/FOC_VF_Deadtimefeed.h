/*
 * File: FOC_VF_Deadtimefeed.h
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

#ifndef FOC_VF_Deadtimefeed_h_
#define FOC_VF_Deadtimefeed_h_
#ifndef FOC_VF_Deadtimefeed_COMMON_INCLUDES_
#define FOC_VF_Deadtimefeed_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                /* FOC_VF_Deadtimefeed_COMMON_INCLUDES_ */

#include "FOC_VF_Deadtimefeed_types.h"
#include "FV_Controler.h"
#include "AntiPark.h"
#include "rtGetNaN.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>/Deadtime_Conpension' */
typedef struct {
  real32_T dir_a;                      /* '<S2>/PredictSectorComp' */
  real32_T dir_b;                      /* '<S2>/PredictSectorComp' */
  real32_T dir_c;                      /* '<S2>/PredictSectorComp' */
} DW_Deadtime_Conpension_FOC_VF_T;

/* Block signals (default storage) */
typedef struct {
  real_T DiscreteTimeIntegrator3;      /* '<S39>/Discrete-Time Integrator3' */
  real_T UnitDelay;                    /* '<S24>/Unit Delay' */
  real_T Switch1;                      /* '<S24>/Switch1' */
  real_T Gain4;                        /* '<S21>/Gain4' */
  real_T sine_cosine_o1;               /* '<S23>/sine_cosine' */
  real_T sine_cosine_o2;               /* '<S23>/sine_cosine' */
  real_T Product2;                     /* '<S34>/Product2' */
  real_T DiscreteTimeIntegrator3_o;    /* '<S40>/Discrete-Time Integrator3' */
  real_T Product3;                     /* '<S34>/Product3' */
  real_T Add1;                         /* '<S34>/Add1' */
  real_T DiscreteTimeIntegrator;       /* '<S21>/Discrete-Time Integrator' */
  real_T Product;                      /* '<S35>/Product' */
  real_T Product_b;                    /* '<S38>/Product' */
  real_T Gain1;                        /* '<S35>/Gain1' */
  real_T Add;                          /* '<S35>/Add' */
  real_T Gain2;                        /* '<S35>/Gain2' */
  real_T Divide2;                      /* '<S21>/Divide2' */
  real_T Sign;                         /* '<S21>/Sign' */
  real_T Divide1;                      /* '<S21>/Divide1' */
  real_T Sum1;                         /* '<S21>/Sum1' */
  real_T Divide;                       /* '<S21>/Divide' */
  real_T Gain;                         /* '<S21>/Gain' */
  real_T Gain1_p;                      /* '<S24>/Gain1' */
  real_T Add_b;                        /* '<S24>/Add' */
  real_T Gain1_n;                      /* '<S33>/Gain1' */
  real_T Gain2_j;                      /* '<S33>/Gain2' */
  real_T Product_k;                    /* '<S34>/Product' */
  real_T Product1;                     /* '<S34>/Product1' */
  real_T Add_e;                        /* '<S34>/Add' */
  real_T Gain3;                        /* '<S33>/Gain3' */
  real_T Gain4_l;                      /* '<S33>/Gain4' */
  real_T Product2_k;                   /* '<S37>/Product2' */
  real_T Product3_p;                   /* '<S37>/Product3' */
  real_T Add1_l;                       /* '<S37>/Add1' */
  real_T Product_p;                    /* '<S41>/Product' */
  real_T Product_c;                    /* '<S39>/Product' */
  real_T Product_j;                    /* '<S42>/Product' */
  real_T Product_f;                    /* '<S43>/Product' */
  real_T Add_c;                        /* '<S39>/Add' */
  real_T Product_ff;                   /* '<S37>/Product' */
  real_T Product1_o;                   /* '<S37>/Product1' */
  real_T Add_j;                        /* '<S37>/Add' */
  real_T Product_e;                    /* '<S44>/Product' */
  real_T Product_d;                    /* '<S40>/Product' */
  real_T Product_j0;                   /* '<S45>/Product' */
  real_T Product_g;                    /* '<S46>/Product' */
  real_T Product_h;                    /* '<S47>/Product' */
  real_T Add_d;                        /* '<S40>/Add' */
  real_T VectorConcatenate[3];         /* '<S20>/Vector Concatenate' */
  real_T Add1_k;                       /* '<S24>/Add1' */
  real_T Switch;                       /* '<S24>/Switch' */
  real_T Subtract;                     /* '<S24>/Subtract' */
  real32_T Gain_c[3];                  /* '<Root>/Gain' */
  real32_T Divide_m[3];                /* '<S18>/Divide' */
  real32_T Saturation2[3];             /* '<S16>/Saturation2' */
  real32_T Sum;                        /* '<S16>/Sum' */
  real32_T Gain_a;                     /* '<S16>/Gain' */
  real32_T Sum1_k;                     /* '<S16>/Sum1' */
  real32_T Sum2;                       /* '<S16>/Sum2' */
  real32_T Sum3;                       /* '<S16>/Sum3' */
  real32_T Product_l[3];               /* '<S16>/Product' */
  real32_T Gain_n;                     /* '<S32>/Gain' */
  real32_T Gain1_g;                    /* '<S32>/Gain1' */
  real32_T Gain4_i;                    /* '<S32>/Gain4' */
  real32_T Add_g;                      /* '<S32>/Add' */
  real32_T Gain2_g;                    /* '<S32>/Gain2' */
  real32_T Gain3_n;                    /* '<S32>/Gain3' */
  real32_T Add1_b;                     /* '<S32>/Add1' */
  real32_T Tabc[3];                    /* '<S5>/SVPWM_Dwell' */
  real32_T DataTypeConversion1;        /* '<S3>/Data Type Conversion1' */
  real32_T sin_c;                      /* '<S3>/Sin' */
  real32_T cos_h;                      /* '<S3>/cos' */
  real32_T U_alpha_out;                /* '<S2>/PredictSectorComp' */
  real32_T U_beta_out;                 /* '<S2>/PredictSectorComp' */
  real32_T Add_h;                      /* '<S1>/Add' */
  real32_T Subtract_n;                 /* '<S1>/Subtract' */
  uint8_T sector;                      /* '<S5>/Sector_Detection' */
  boolean_T Compare;                   /* '<S26>/Compare' */
  boolean_T Compare_e;                 /* '<S25>/Compare' */
  B_FV_Controler_FOC_VF_Deadtim_T FV_Controler;/* '<Root>/FV_Controler' */
  B_AntiPark_FOC_VF_Deadtimefee_T AntiPark;/* '<Root>/AntiPark' */
} B_FOC_VF_Deadtimefeed_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T DiscreteTimeIntegrator3_DSTATE;/* '<S39>/Discrete-Time Integrator3' */
  real_T UnitDelay_DSTATE;             /* '<S24>/Unit Delay' */
  real_T DiscreteTimeIntegrator3_DSTAT_p;/* '<S40>/Discrete-Time Integrator3' */
  real_T DiscreteTimeIntegrator_DSTATE;/* '<S21>/Discrete-Time Integrator' */
  real_T Add1_DWORK1;                  /* '<S24>/Add1' */
  uint8_T DiscreteTimeIntegrator3_IC_LOAD;/* '<S39>/Discrete-Time Integrator3' */
  uint8_T DiscreteTimeIntegrator3_IC_LO_k;/* '<S40>/Discrete-Time Integrator3' */
  DW_FV_Controler_FOC_VF_Deadti_T FV_Controler;/* '<Root>/FV_Controler' */
  DW_Deadtime_Conpension_FOC_VF_T Deadtime_Conpension;/* '<Root>/Deadtime_Conpension' */
} DW_FOC_VF_Deadtimefeed_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real_T IndexVector;            /* '<S38>/Index Vector' */
  const real_T IndexVector1;           /* '<S38>/Index Vector1' */
  const real_T Add;                    /* '<S38>/Add' */
  const real_T IndexVector_d;          /* '<S39>/Index Vector' */
  const real_T IndexVector_c;          /* '<S41>/Index Vector' */
  const real_T IndexVector_n;          /* '<S42>/Index Vector' */
  const real_T IndexVector2;           /* '<S42>/Index Vector2' */
  const real_T IndexVector_m;          /* '<S43>/Index Vector' */
  const real_T IndexVector_o;          /* '<S40>/Index Vector' */
  const real_T IndexVector_oe;         /* '<S44>/Index Vector' */
  const real_T IndexVector_f;          /* '<S45>/Index Vector' */
  const real_T IndexVector1_g;         /* '<S45>/Index Vector1' */
  const real_T IndexVector_oo;         /* '<S46>/Index Vector' */
  const real_T IndexVector_di;         /* '<S47>/Index Vector' */
  const real32_T Switch;               /* '<S16>/Switch' */
  const real32_T IndexVector_e;        /* '<S21>/Index Vector' */
  const real32_T IndexVector1_b;       /* '<S21>/Index Vector1' */
  const real32_T IndexVector2_j;       /* '<S21>/Index Vector2' */
  const real32_T Gain;                 /* '<S18>/Gain' */
  ConstB_FV_Controler_FOC_VF_De_T FV_Controler;/* '<Root>/FV_Controler' */
} ConstB_FOC_VF_Deadtimefeed_T;

/* Real-time Model Data Structure */
struct tag_RTM_FOC_VF_Deadtimefeed_T {
  const char_T * volatile errorStatus;
};

/* Block signals (default storage) */
extern B_FOC_VF_Deadtimefeed_T FOC_VF_Deadtimefeed_B;

/* Block states (default storage) */
extern DW_FOC_VF_Deadtimefeed_T FOC_VF_Deadtimefeed_DW;
extern const ConstB_FOC_VF_Deadtimefeed_T FOC_VF_Deadtimefeed_ConstB;/* constant block i/o */

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern real32_T spd_ref;               /* '<Root>/spd_ref' */
extern real32_T current_phase_a;       /* '<Root>/current_phase_a1' */
extern real32_T current_phase_b;       /* '<Root>/current_phase_b1' */
extern real32_T current_phase_c;       /* '<Root>/current_phase_c1' */
extern real32_T duty_abc[3];           /* '<Root>/Data Type Conversion2'
                                        * 半周期占空比
                                        */

/* Model entry point functions */
extern void FOC_VF_Deadtimefeed_initialize(void);
extern void FOC_VF_Deadtimefeed_step(void);
extern void FOC_VF_Deadtimefeed_terminate(void);

/* Real-time Model object */
extern RT_MODEL_FOC_VF_Deadtimefeed_T *const FOC_VF_Deadtimefeed_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S7>/Scope' : Unused code path elimination
 * Block '<S21>/Abs' : Unused code path elimination
 * Block '<S21>/Add' : Unused code path elimination
 * Block '<S21>/Product3' : Unused code path elimination
 * Block '<S21>/Product4' : Unused code path elimination
 * Block '<S22>/Add' : Unused code path elimination
 * Block '<S22>/Add2' : Unused code path elimination
 * Block '<S22>/Add4' : Unused code path elimination
 * Block '<S22>/Constant' : Unused code path elimination
 * Block '<S22>/Gain' : Unused code path elimination
 * Block '<S22>/Gain1' : Unused code path elimination
 * Block '<S22>/Gain2' : Unused code path elimination
 * Block '<S27>/Constant' : Unused code path elimination
 * Block '<S27>/Mod' : Unused code path elimination
 * Block '<S27>/polepair' : Unused code path elimination
 * Block '<S22>/Product' : Unused code path elimination
 * Block '<S22>/Product1' : Unused code path elimination
 * Block '<S22>/Product11' : Unused code path elimination
 * Block '<S22>/Product12' : Unused code path elimination
 * Block '<S22>/Product2' : Unused code path elimination
 * Block '<S22>/Product3' : Unused code path elimination
 * Block '<S22>/Product4' : Unused code path elimination
 * Block '<Root>/Scope' : Unused code path elimination
 * Block '<Root>/Scope1' : Unused code path elimination
 * Block '<Root>/Scope2' : Unused code path elimination
 * Block '<Root>/Scope5' : Unused code path elimination
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'FOC_VF_Deadtimefeed'
 * '<S1>'   : 'FOC_VF_Deadtimefeed/AntiPark'
 * '<S2>'   : 'FOC_VF_Deadtimefeed/Deadtime_Conpension'
 * '<S3>'   : 'FOC_VF_Deadtimefeed/FV_Controler'
 * '<S4>'   : 'FOC_VF_Deadtimefeed/Inverter_PMSM'
 * '<S5>'   : 'FOC_VF_Deadtimefeed/SVPWM'
 * '<S6>'   : 'FOC_VF_Deadtimefeed/Deadtime_Conpension/PredictSectorComp'
 * '<S7>'   : 'FOC_VF_Deadtimefeed/FV_Controler/SpdToAngle'
 * '<S8>'   : 'FOC_VF_Deadtimefeed/FV_Controler/SpdToVol'
 * '<S9>'   : 'FOC_VF_Deadtimefeed/FV_Controler/SpdToAngle/WrapElectricalAngle'
 * '<S10>'  : 'FOC_VF_Deadtimefeed/FV_Controler/SpdToVol/If Action Subsystem'
 * '<S11>'  : 'FOC_VF_Deadtimefeed/FV_Controler/SpdToVol/If Action Subsystem1'
 * '<S12>'  : 'FOC_VF_Deadtimefeed/FV_Controler/SpdToVol/If Action Subsystem2'
 * '<S13>'  : 'FOC_VF_Deadtimefeed/FV_Controler/SpdToVol/If Action Subsystem3'
 * '<S14>'  : 'FOC_VF_Deadtimefeed/FV_Controler/SpdToVol/If Action Subsystem4'
 * '<S15>'  : 'FOC_VF_Deadtimefeed/FV_Controler/SpdToVol/If Action Subsystem5'
 * '<S16>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Average-Value Inverter'
 * '<S17>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM'
 * '<S18>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Tabc2Dabc'
 * '<S19>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete'
 * '<S20>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete'
 * '<S21>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Mechanical and Angle'
 * '<S22>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Motor Units1'
 * '<S23>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic'
 * '<S24>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Mechanical and Angle/Int1'
 * '<S25>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Mechanical and Angle/Int1/Compare To Constant'
 * '<S26>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Mechanical and Angle/Int1/Compare To Constant1'
 * '<S27>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Motor Units1/MechToElect'
 * '<S28>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Motor Units1/Power Accounting Bus Creator'
 * '<S29>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Motor Units1/Power Accounting Bus Creator/PwrNotTrnsfrd Input'
 * '<S30>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Motor Units1/Power Accounting Bus Creator/PwrStored Input'
 * '<S31>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/Motor Units1/Power Accounting Bus Creator/PwrTrnsfrd Input'
 * '<S32>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/Clarke Transform'
 * '<S33>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/Inverse Clarke Transform'
 * '<S34>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/Inverse Park Transform'
 * '<S35>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/Machine Torque'
 * '<S36>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit'
 * '<S37>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/Park Transform'
 * '<S38>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/Machine Torque/Subsystem'
 * '<S39>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit/D Axis Stator Voltage'
 * '<S40>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit/Q Axis Stator Voltage'
 * '<S41>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit/D Axis Stator Voltage/Subsystem'
 * '<S42>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit/D Axis Stator Voltage/Subsystem1'
 * '<S43>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit/D Axis Stator Voltage/Subsystem2'
 * '<S44>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit/Q Axis Stator Voltage/Subsystem'
 * '<S45>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit/Q Axis Stator Voltage/Subsystem1'
 * '<S46>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit/Q Axis Stator Voltage/Subsystem2'
 * '<S47>'  : 'FOC_VF_Deadtimefeed/Inverter_PMSM/Surface Mount PMSM/PMSM Torque Input Exterior Discrete/PMSM Torque Input Core Discrete/PMSM Electromagnetic/PMSM Equivalent Circuit/Q Axis Stator Voltage/Subsystem3'
 * '<S48>'  : 'FOC_VF_Deadtimefeed/SVPWM/SVPWM_Dwell'
 * '<S49>'  : 'FOC_VF_Deadtimefeed/SVPWM/Sector_Detection'
 */
#endif                                 /* FOC_VF_Deadtimefeed_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
