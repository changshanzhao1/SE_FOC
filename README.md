# SE_FOC：STM32G431 开环 VF 与死区补偿

本仓库包含一个基于 STM32G431 的开环电机控制工程。控制算法由 MATLAB/Simulink 建模并生成 C 代码，使用开环 VF（电压-频率）控制，并加入死区补偿。

## 工程内容

- `G431_FOC_simulink_VF/`: STM32CubeMX、Keil MDK 和 Simulink 工程文件。
- `G431_FOC_simulink_VF/Core/`: STM32 应用代码与外设初始化。
- `G431_FOC_simulink_VF/Drivers/`: STM32G4 HAL 与 CMSIS 驱动。
- `G431_FOC_simulink_VF/MATLAB/`: Simulink 生成并由 Keil 工程引用的 C/H 文件。
- `G431_FOC_simulink_VF/model/`: Simulink 模型 `FOC_VF_Deadtimefeed.slx` 及其数据字典。
- `G431_FOC_simulink_VF/G431_FOC.ioc`: CubeMX 配置。
- `G431_FOC_simulink_VF/MDK-ARM/G431_FOC.uvprojx`: Keil 工程文件。

## 打开方式

1. 用 Keil MDK 打开 `G431_FOC_simulink_VF/MDK-ARM/G431_FOC.uvprojx`，选择与硬件匹配的调试器和下载配置后编译、下载。
2. 用 MATLAB/Simulink 打开 `G431_FOC_simulink_VF/model/FOC_VF_Deadtimefeed.slx`。模型使用同目录下的数据字典文件。
3. 若修改模型并重新生成代码，请确认生成的 C/H 文件同步到 `G431_FOC_simulink_VF/MATLAB/`，因为 Keil 工程从该目录引用模型代码。

## 说明

这是用于实验和验证的开环控制工程。电机接线、母线电压、PWM/死区与保护参数应按实际硬件检查后再上电运行。编译产物和 Keil 本机界面状态文件不纳入版本管理。