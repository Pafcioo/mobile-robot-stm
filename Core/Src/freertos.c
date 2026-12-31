/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "motor.h"
#include "uart_msg.h"
#include "tim.h"
#include "distance_sensor.h"
#include "filter.h"
#include "math.h"
#include "logger.h"
#include "pid_controller.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define FLAG_SAMPLE 0x01
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
extern UartMsg esp;
extern UartMsg stlink;
extern Motor motor_left;
extern Motor motor_right;
extern Logger log_distance;
DistanceSensor sensor;
Filter iir_filter;
uint16_t filtered_meas;

volatile uint32_t dt_ms;

uint16_t ref_mm = 300;
uint16_t deadzone = 10;
pid_parameters pid_params = {
  .dt = 0.05,
  .Kp = 0.209462568472119f,
  .Ki = 0.0f,
  .Kd = 0.0131299638864416f,
  .N = 2.0468490259246f
};
float32_t u;
/* USER CODE END Variables */
/* Definitions for LED1Task */
osThreadId_t LED1TaskHandle;
const osThreadAttr_t LED1Task_attributes = {
  .name = "LED1Task",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for LED2Task */
osThreadId_t LED2TaskHandle;
const osThreadAttr_t LED2Task_attributes = {
  .name = "LED2Task",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for UARTTask */
osThreadId_t UARTTaskHandle;
const osThreadAttr_t UARTTask_attributes = {
  .name = "UARTTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for SensorTask */
osThreadId_t SensorTaskHandle;
const osThreadAttr_t SensorTask_attributes = {
  .name = "SensorTask",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ControllerTask */
osThreadId_t ControllerTaskHandle;
const osThreadAttr_t ControllerTask_attributes = {
  .name = "ControllerTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for myQueue01 */
osMessageQueueId_t myQueue01Handle;
const osMessageQueueAttr_t myQueue01_attributes = {
  .name = "myQueue01"
};
/* Definitions for MotorCmdQueue */
osMessageQueueId_t MotorCmdQueueHandle;
const osMessageQueueAttr_t MotorCmdQueue_attributes = {
  .name = "MotorCmdQueue"
};
/* Definitions for sampling_sensor */
osTimerId_t sampling_sensorHandle;
const osTimerAttr_t sampling_sensor_attributes = {
  .name = "sampling_sensor"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
static void Handle_Line(const char *text, MotorCommand *cmd);
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartTask02(void *argument);
void StartTask03(void *argument);
void StartTask04(void *argument);
void StartTask05(void *argument);
void SensorTimerCallback(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* Create the timer(s) */
  /* creation of sampling_sensor */
  sampling_sensorHandle = osTimerNew(SensorTimerCallback, osTimerPeriodic, NULL, &sampling_sensor_attributes);

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of myQueue01 */
  myQueue01Handle = osMessageQueueNew (1, sizeof(uint16_t), &myQueue01_attributes);

  /* creation of MotorCmdQueue */
  MotorCmdQueueHandle = osMessageQueueNew (8, sizeof(MotorCommand), &MotorCmdQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of LED1Task */
  LED1TaskHandle = osThreadNew(StartDefaultTask, NULL, &LED1Task_attributes);

  /* creation of LED2Task */
  LED2TaskHandle = osThreadNew(StartTask02, NULL, &LED2Task_attributes);

  /* creation of UARTTask */
  UARTTaskHandle = osThreadNew(StartTask03, NULL, &UARTTask_attributes);

  /* creation of SensorTask */
  SensorTaskHandle = osThreadNew(StartTask04, NULL, &SensorTask_attributes);

  /* creation of ControllerTask */
  ControllerTaskHandle = osThreadNew(StartTask05, NULL, &ControllerTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the LED1Task thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    HAL_GPIO_TogglePin(LD1_GPIO_Port,LD1_Pin);
    osDelay(500);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartTask02 */
/**
* @brief Function implementing the LED2Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask02 */
void StartTask02(void *argument)
{
  /* USER CODE BEGIN StartTask02 */
  /* Infinite loop */
  for(;;)
  {
    HAL_GPIO_TogglePin(LD2_GPIO_Port,LD2_Pin);
    osDelay(1000);
  }
  /* USER CODE END StartTask02 */
}

/* USER CODE BEGIN Header_StartTask03 */
/**
* @brief Function implementing the UARTTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask03 */
void StartTask03(void *argument)
{
  /* USER CODE BEGIN StartTask03 */
  char text[UART_MSG_MAX_LEN+1];
  UartMsg *ports[] = {&esp, &stlink};
  MotorCommand cmd = {0};               /* shared by both ports, the newest command wins */
  /* Infinite loop */
  for(;;)
  {
    for(int i = 0; i < 2; i++)
    {
      /* The UART interrupt also changes queue_count, so block it while reading */
      taskENTER_CRITICAL();
      bool received = UartMsg_Read(ports[i], text, sizeof(text));
      taskEXIT_CRITICAL();
      if(received) Handle_Line(text, &cmd);
    }
    osDelay(10);
  }
  /* USER CODE END StartTask03 */
}

/* USER CODE BEGIN Header_StartTask04 */
/**
* @brief Function implementing the SensorTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask04 */
void StartTask04(void *argument)
{
  /* USER CODE BEGIN StartTask04 */
  sensor_init(&sensor);
  while(sensor.distance_sensor_init_status != VL53L0X_ERROR_NONE)
  {
    osDelay(1000);
    sensor_init(&sensor);
  }
  filter_init(&iir_filter);
  uint32_t last = 0;
  osTimerStart(sampling_sensorHandle, 50);
  uint8_t no_new_meas_ctn = 0;
  /* Infinite loop */
  for(;;)
  {
    osThreadFlagsWait(FLAG_SAMPLE, osFlagsWaitAny, osWaitForever);
    sensor.ranging_status = continuous_measure(&sensor);
    uint32_t now = HAL_GetTick();
    dt_ms = now - last;
    last = now;
    if(sensor.new_data)
    {
      logger_send_value(&log_distance, sensor.range_mm);
      filtered_meas = update_meas(&iir_filter, sensor.range_mm);
      osMessageQueuePut(myQueue01Handle, &filtered_meas, 0, 0);
      no_new_meas_ctn = 0;
    }
    else{
      if(no_new_meas_ctn < 4) no_new_meas_ctn++;
      if(no_new_meas_ctn == 4) iir_filter.first_meas = true;
    }
  }
  /* USER CODE END StartTask04 */
}

/* USER CODE BEGIN Header_StartTask05 */
/**
* @brief Function implementing the ControllerTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask05 */
void StartTask05(void *argument)
{
  /* USER CODE BEGIN StartTask05 */
  MotorCommand cmd = {0};               /* starts in MODE_MANUAL, stopped */
  DriveMode active_mode = MODE_MANUAL;
  pid_controller controller = {
  .param = pid_params,
  .first_meas = true
  };
  /* Infinite loop */
  for(;;)
  {
    uint16_t range_mm;
    /* Take all waiting commands, only the newest one counts */
    while(osMessageQueueGet(MotorCmdQueueHandle, &cmd, NULL, 0) == osOK)
    {
    }

    if(cmd.mode != active_mode)
    {
      /* Stop now, AUTO may wait up to 200 ms for its first measurement */
      active_mode = cmd.mode;
      pid_reset(&controller);
      Set_Motor_PWM(&htim3, &motor_left, 0.0f);
      Set_Motor_PWM(&htim3, &motor_right, 0.0f);
    }

    if(active_mode == MODE_MANUAL)
    {
      /* Manual drive: the distance sensor does not stop the robot here */
      Set_Motor_PWM(&htim3, &motor_left, cmd.left);
      Set_Motor_PWM(&htim3, &motor_right, cmd.right);
      /* Drop measurements, so AUTO does not start from an old one */
      osMessageQueueReset(myQueue01Handle);
      osDelay(10);
      continue;
    }

    /* MODE_AUTO: P controller */
    if(osMessageQueueGet(myQueue01Handle, &range_mm, NULL, 200) == osOK)
    {
      u = calculate_discrete_pid(&controller, ref_mm, range_mm);
      if(fabsf((float)(range_mm - ref_mm)) < deadzone)
      {
        u = 0;
      }
      float max_pwm = fabsf(cmd.left);
      if(u > max_pwm) u = max_pwm;
      if(u < -max_pwm) u = -max_pwm;
      Set_Motor_PWM(&htim3, &motor_left, u);
      Set_Motor_PWM(&htim3, &motor_right, u);
    }
    else{
      HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);
      Set_Motor_PWM(&htim3, &motor_left, 0.0f);
      Set_Motor_PWM(&htim3, &motor_right, 0.0f);
      pid_reset(&controller);
    }
  }
  /* USER CODE END StartTask05 */
}

/* SensorTimerCallback function */
void SensorTimerCallback(void *argument)
{
  /* USER CODE BEGIN SensorTimerCallback */
  osThreadFlagsSet(SensorTaskHandle, FLAG_SAMPLE);
  /* USER CODE END SensorTimerCallback */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* Executes one received line, the same way for both ports. Unknown lines are ignored. */
static void Handle_Line(const char *text, MotorCommand *cmd)
{
  bool log_enabled;

  if(Parse_PWM(text, cmd))
  {
    osMessageQueuePut(MotorCmdQueueHandle, cmd, 0, 0);
  }
  else if(Parse_Mode(text, &cmd->mode))
  {
    /* New mode always starts from standstill, until the next PWM= */
    cmd->left = 0.0f;
    cmd->right = 0.0f;
    osMessageQueuePut(MotorCmdQueueHandle, cmd, 0, 0);
  }
  else if(Parse_Log(text, &log_enabled))
  {
    logger_set_enabled(&log_distance, log_enabled);
  }
}

/* USER CODE END Application */

