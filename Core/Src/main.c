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
#include "eth.h"
#include "i2c.h"
#include "stm32f7xx_hal_tim.h"
#include "tim.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "uart_msg.h"
#include "motor.h"
#include "vl53l0x_api.h"
#include <stdint.h>
#include <stdio.h>
#include "logger.h"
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
UartMsg esp;
UartMsg stlink;
char text[UART_MSG_MAX_LEN+1];

Motor motor_left = {
    .PWMvalue_motor_debug = 0,
    .PWMValue_motor = 0.0f,
    .PWMChannel_motor = TIM_CHANNEL_1,
    .PWM_timeout = 100
};

Motor motor_right = {
    .PWMvalue_motor_debug = 0,
    .PWMValue_motor = 0.0f,
    .PWMChannel_motor = TIM_CHANNEL_2,
    .PWM_timeout = 100
};

VL53L0X_Dev_t distance_sensor;
VL53L0X_Error distance_sensor_init_status;
uint16_t range_mm;
VL53L0X_Error ranging_status;
VL53L0X_RangingMeasurementData_t RangingMeasurementData;

Logger logger_u;
Logger logger_range;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    UartMsg_RxCpltCallback(&esp, huart);
    UartMsg_RxCpltCallback(&stlink, huart);
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    UartMsg_TxCpltCallback(&esp, huart);
    UartMsg_TxCpltCallback(&stlink, huart);
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    UartMsg_ErrorCallback(&esp, huart);
    UartMsg_ErrorCallback(&stlink, huart);
}

VL53L0X_Error sensor_init(void)
{
  VL53L0X_Error Status = VL53L0X_ERROR_NONE;
  uint32_t refSpadCount;
  uint8_t isApertureSpads;
  uint8_t VhvSettings;
  uint8_t PhaseCal;
  Status = VL53L0X_DataInit(&distance_sensor);
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_StaticInit(&distance_sensor);
  }
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_PerformRefCalibration(&distance_sensor,
            &VhvSettings, &PhaseCal);
  }
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_PerformRefSpadManagement(&distance_sensor,
        		&refSpadCount, &isApertureSpads);
  }
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_SetDeviceMode(&distance_sensor, VL53L0X_DEVICEMODE_CONTINUOUS_RANGING);
  }
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_StartMeasurement(&distance_sensor);
  }
  return Status;
}

VL53L0X_Error continuous_measure(void)
{
  VL53L0X_Error Status = VL53L0X_ERROR_NONE;
  if(distance_sensor_init_status == VL53L0X_ERROR_NONE)
  {
    uint8_t data_ready = 0;
    Status = VL53L0X_GetMeasurementDataReady(&distance_sensor, &data_ready);
    if(Status == VL53L0X_ERROR_NONE && data_ready==1)
    {
      Status = VL53L0X_GetRangingMeasurementData(&distance_sensor,
        &RangingMeasurementData);
      if(Status == VL53L0X_ERROR_NONE){
        if(RangingMeasurementData.RangeStatus == 0)
        {
          range_mm = RangingMeasurementData.RangeMilliMeter;
        }
        Status = VL53L0X_ClearInterruptMask(&distance_sensor, VL53L0X_REG_SYSTEM_INTERRUPT_GPIO_NEW_SAMPLE_READY);
      }
    }
  }
  else{
    return VL53L0X_ERROR_CONTROL_INTERFACE;
  }
  return Status;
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

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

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
  MX_ETH_Init();
  MX_USART3_UART_Init();
  MX_USB_OTG_FS_PCD_Init();
  MX_USART6_UART_Init();
  MX_TIM3_Init();
  MX_I2C1_Init();
  MX_TIM7_Init();
  /* USER CODE BEGIN 2 */
  UartMsg_Init(&esp, &huart6);
  UartMsg_Init(&stlink, &huart3);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  distance_sensor.I2cDevAddr = 0x52;
  distance_sensor_init_status = sensor_init();
  logger_init(&logger_range, &huart3);
  __HAL_TIM_CLEAR_FLAG(&htim7, TIM_FLAG_UPDATE);
  HAL_TIM_Base_Start_IT(&htim7);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    if(UartMsg_Read(&stlink, text, sizeof(text)))
    {
      Set_Motor_Speed(&htim3, &motor_left, text);
      Set_Motor_Speed(&htim3, &motor_right, text);
    }
    ranging_status = continuous_measure();
    if (logger_range.is_ready) {
      logger_range.is_ready = false;
      logger_send_value(&logger_range, (const uint32_t)range_mm);
    }
    // if(UartMsg_Read(&esp, text, sizeof(text)))
    // {
    //   UartMsg_Send(&stlink, text);
    // }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 96;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM7 && ranging_status == VL53L0X_ERROR_NONE)
  {
    logger_range.is_ready = true;
  }
}
/* USER CODE END 4 */

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x0;
  MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
  MPU_InitStruct.SubRegionDisable = 0x87;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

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
#ifdef USE_FULL_ASSERT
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
