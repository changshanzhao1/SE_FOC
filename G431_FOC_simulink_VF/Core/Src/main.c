/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "comp.h"
#include "dac.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "FOC_VF_Deadtimefeed.h"
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
		if (htim->Instance == TIM3)
		{
				// 每 0.1ms 执行一次
				current_phase_a = adc_current_phase_a;
				current_phase_b = adc_current_phase_c;
				current_phase_c = adc_current_phase_b;

				FOC_VF_Deadtimefeed_step();
				__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, (uint32_t)(8500.0f * duty_abc[0]));
				__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, (uint32_t)(8500.0f * duty_abc[1]));
				__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, (uint32_t)(8500.0f * duty_abc[2]));
		}
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_COMP3_Init();
  MX_COMP4_Init();
  MX_DAC1_Init();
  MX_DAC3_Init();
  MX_I2C1_Init();
  MX_TIM1_Init();
  MX_USART2_UART_Init();
  MX_SPI1_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
	if (HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED) != HAL_OK ||
	    HAL_ADCEx_Calibration_Start(&hadc2, ADC_SINGLE_ENDED) != HAL_OK)
	{
	  Error_Handler();
	}
	if (HAL_ADCEx_InjectedStart_IT(&hadc1) != HAL_OK ||
	    HAL_ADCEx_InjectedStart_IT(&hadc2) != HAL_OK)
	{
	  Error_Handler();
	}
	
	FOC_VF_Deadtimefeed_initialize();

	__HAL_TIM_DISABLE_IT(&htim1, TIM_IT_BREAK);

	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 4250);
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 4250);
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 4250);

	/* 启动三相上桥臂 PWM */
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
	/* CH4 is an internal ADC trigger reference; no CH4 GPIO is configured. */
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);

	/* 启动三相下桥臂互补 PWM */
	HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
	HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
	HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
	
	/* 高级定时器 TIM1 需要使能主输出 MOE，否则 PWM 可能不会真正输出 */
	__HAL_TIM_MOE_ENABLE(&htim1);
	
	/* 初始化模型数据 */

	
	/* 启用TIM3的中断 */	
	/* TIM3 trigger mode starts on the next TIM1 TRGO update. */
	__HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);
	if (HAL_TIM_Base_Start_IT(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		static uint32_t uart_adc_tick;
		static uint8_t uart_adc_packet[sizeof(float) * 3U + 4U];
		static const uint8_t uart_tail[4] = {0x00U, 0x00U, 0x80U, 0x7FU};
		uint32_t now = HAL_GetTick();

		/* 1000 frames/s; a 16-byte frame takes about 0.69 ms at 230400 8N1. */
		if ((uint32_t)(now - uart_adc_tick) >= 1U)
		{
			float phase_a;
			float phase_b;
			float phase_c;
			uint32_t primask = __get_PRIMASK();
			__disable_irq();
			phase_a = adc_current_phase_a;
			phase_b = adc_current_phase_b;
			phase_c = adc_current_phase_c;
			if (primask == 0U)
			{
				__enable_irq();
			}

			uart_adc_tick = now;
			memcpy(&uart_adc_packet[0], &phase_a, sizeof(phase_a));
			memcpy(&uart_adc_packet[sizeof(float)], &phase_b, sizeof(phase_b));
			memcpy(&uart_adc_packet[2U * sizeof(float)], &phase_c, sizeof(phase_c));
			memcpy(&uart_adc_packet[3U * sizeof(float)], uart_tail, sizeof(uart_tail));
			(void)HAL_UART_Transmit(&huart2, uart_adc_packet, sizeof(uart_adc_packet), 5U);
		}
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
