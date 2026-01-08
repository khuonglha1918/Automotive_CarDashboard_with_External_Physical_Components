/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include <math.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#define TEMP_THRESHOLD 20.0f				// ngưỡng nhiệt độ
#define SOF 0xA5
#define EOF 0x5A

// Danh sách macro các chức năng cần UART truyền nhận
#define ID_SEATBELT 0x01
#define ID_BEAM 0x02
#define ID_COOLANT 0x03
#define ID_GEAR 0x04
#define ID_SOC 0x05
#define ID_VBAT 0x06

#define MAX17048_ADDR (0x36 << 1)

// *** IMPORTANT: Set this to your actual battery capacity in mAh ***
#define BATTERY_CAPACITY_MAH 2000.0f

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
ADC_HandleTypeDef hadc1;

I2C_HandleTypeDef hi2c2;

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim4;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
float g_charge_consumed_mAh = 0.0f;
float g_energy_consumed_mWh = 0.0f;

uint16_t ADC_val;
float temp;

int16_t encoder_counter = 0;
int16_t last_encoder_counter = 0;
uint8_t LED_idx = 0;						// 0: tắt, 1: LED4, 2: LED5, 3: LED6, 4: LED7

GPIO_TypeDef* led_ports[] = {GPIOB, GPIOB, GPIOB, GPIOB};
uint16_t led_pins[] = {GPIO_PIN_12, GPIO_PIN_13, GPIO_PIN_14, GPIO_PIN_15};

uint8_t last_SW1_state = 1;
uint8_t tx_buff[8];
uint8_t sequence_number = 0;

uint8_t get_lowbeam_status();
uint8_t get_highbeam_status();

volatile uint8_t seatbelt_flag = 0;

uint8_t last_beam_byte = 0;
uint8_t last_seatbelt_status = 0;
uint8_t last_gear_pos = 1;					// Rotary bắt đầu từ chế độ "N" (1)

static HAL_StatusTypeDef MAX17048_Read16(uint8_t reg, uint16_t *val)
{
    uint8_t buf[2];
    HAL_StatusTypeDef st = HAL_I2C_Mem_Read(&hi2c2, MAX17048_ADDR, reg, I2C_MEMADD_SIZE_8BIT, buf, 2, 100);
    if (st != HAL_OK) return st;
    *val = ((uint16_t)buf[0] << 8) | buf[1];
    return HAL_OK;
}

static HAL_StatusTypeDef MAX17048_Write16(uint8_t reg, uint16_t val)
{
    uint8_t buf[2];
    buf[0] = (val >> 8) & 0xFF;
    buf[1] = val & 0xFF;
    return HAL_I2C_Mem_Write(&hi2c2, MAX17048_ADDR, reg, I2C_MEMADD_SIZE_8BIT, buf, 2, 100);
}

float MAX17048_GetVoltage(void)
{
    uint16_t raw;
    if (MAX17048_Read16(0x02, &raw) != HAL_OK) return 0.0f;

    // MAX17048: 16-bit resolution, 78.125 uV/bit
    return raw * 0.000078125f;
}

float MAX17048_GetSOC(void)
{
    uint16_t raw;
    if (MAX17048_Read16(0x04, &raw) != HAL_OK) return 0.0f;

    // MAX17048: 1/256% per bit
//    return raw;
    return raw / 256.0f;
}

float MAX17048_GetCRate(void)
{
    int16_t raw;
    if (MAX17048_Read16(0x16, (uint16_t*)&raw) != HAL_OK) return 0.0f;

    // MAX17048: 0.208%/hr per bit
    return raw * 0.208f;
}

void MAX17048_QuickStart(void)
{
    // Write 0x4000 to MODE register (0x06) isn't standard for QuickStart on 17048
    // MAX17048 QuickStart is usually triggering the reset in Command Register or similar.
    // However, legacy 17043 method often works on clones.
    // Correct MAX17048 Software Reset is usually writing 0x5400 to Reg 0xFE (Command)
    // But for QuickStart (SOC Reset):
    MAX17048_Write16(0x06, 0x4000); // Trigger ModelGauge reload
}

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM4_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_I2C2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
  float vbat = 0.0f;
  float soc = 0.0f;
  float crate_per_hr = 0.0f;

  // Coulomb Counting
  float current_mA = 0.0f;
  uint32_t last_tick = 0;
  uint32_t current_tick = 0;
  float dt_hours = 0.0f;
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
  MX_ADC1_Init();
  MX_TIM2_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_I2C2_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);						// khởi động Timer cho PWM (LED2)
  HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);				// khởi động Timer cho rotary encoder (LED4-7);
  __HAL_TIM_SET_COUNTER(&htim4, 0);								// thiết lập giá trị ban đầu cho rotary encoder = 0;

  // khi code đc nạp vào board: ngay lập tức mode "N" phải đc highlight
  LED_idx = 1;
  uint8_t gear_pos_init = LED_idx;
  Encoder_LEDS_Iterate(LED_idx);
  send_packet(ID_GEAR, &gear_pos_init, 1);
  last_gear_pos = LED_idx;
  last_encoder_counter = (int16_t)__HAL_TIM_GET_COUNTER(&htim4);

  // I2C Scan (Optional Debug)
  for(int i = 0; i < 255; i++) {
      if (HAL_I2C_IsDeviceReady(&hi2c2, (uint16_t)(i << 1), 1, 10) == HAL_OK) {
          HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
      }
  }

  MAX17048_QuickStart();
  HAL_Delay(500); // Wait for ModelGauge to settle
  last_tick = HAL_GetTick();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	    // 1. Get Sensor Data
	    vbat = MAX17048_GetVoltage();
	    soc  = MAX17048_GetSOC();
	    crate_per_hr = MAX17048_GetCRate(); // e.g., returns 50.0 for 50%/hr change

	    uint8_t soc_byte = (uint8_t)roundf(soc);	// convert to byte data type
	    send_packet(ID_SOC, &soc_byte, 1);
	    //send_packet(ID_VBAT, &vbat, 1);

	    // 2. Calculate Time Delta
	    current_tick = HAL_GetTick();
	    // (ms) / 1000 / 3600 = hours
	    dt_hours = (current_tick - last_tick) / 3600000.0f;
	    last_tick = current_tick;

	    // 3. Convert C-Rate to Amps
	    // C-Rate is in %/hr.
	    // If rate is 100%/hr (1C), Current = Capacity.
	    // If rate is 1%/hr, Current = 0.01 * Capacity.
	    // Note: This value is signed (+ for Charge, - for Discharge)
	    current_mA = (crate_per_hr / 100.0f) * BATTERY_CAPACITY_MAH;

	    // 4. Coulomb Counter (Integration)
	    // mAh = mA * hours
	    g_charge_consumed_mAh += current_mA * dt_hours;

	    // 5. Energy Counter (Integration)
	    // mWh = V * mA * hours
	    g_energy_consumed_mWh += vbat * current_mA * dt_hours;

	    // For debugging:
	    // current_mA < 0 means discharging
	    // g_charge_consumed_mAh < 0 means net discharge from start

	    //HAL_Delay(100);

	  // Block 1: công tắc 2 mức điều khiển LED1 - xử lý theo luồng Interrupt
	  if (seatbelt_flag) {
		  uint8_t SW1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8);
		  uint8_t current_seatbelt_status = (SW1_state == 0);					// 1: ON, 0: OFF

		  if (current_seatbelt_status != last_seatbelt_status) {
			  if (current_seatbelt_status) HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);
			  else HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);

			  send_packet(ID_SEATBELT, &current_seatbelt_status, 1);			// gửi gói tín hiệu seatbelt chỉ khi xác nhận có sự thay đổi
			  last_seatbelt_status = current_seatbelt_status;
		  }
		  seatbelt_flag = 0;
	  }

	  //------------------------------------------------------------
	  // Block 2: công tắc 3 mức điều khiển LED2
	  uint8_t low_beam_status = get_lowbeam_status();
	  uint8_t high_beam_status = get_highbeam_status();
	  uint8_t current_beam_byte = 0;

	  if (low_beam_status) current_beam_byte |= (1 << 0);
	  if (high_beam_status) current_beam_byte |= (1 << 1);

	  if (low_beam_status) LED2_Brightness(1);
	  else if (high_beam_status) LED2_Brightness(2);
	  else LED2_Brightness(0);

	  if (current_beam_byte != last_beam_byte) {				// gửi gói tín hiệu điều khiển chế độ đèn chỉ khi có thay đổi
		  send_packet(ID_BEAM, &current_beam_byte, 1);
		  last_beam_byte = current_beam_byte;
	  }

	  //------------------------------------------------------------
	  // Block 3: cảm biến nhiệt độ điều khiển LED3
	  static uint32_t last_coolant_send = 0;
	  if (HAL_GetTick() - last_coolant_send > 500) {
		  HAL_ADC_Start(&hadc1);
		  if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK) {
			  ADC_val = HAL_ADC_GetValue(&hadc1);
			  temp = (float)ADC_val * (3300.0f / 4096.0f) / 10.0f;			// công thức chuyển đổi: Nhiệt độ C = (ADC_val / 4096) * (Vref / 10mV/C) với Vref = 3.3V và 4096 ~ giá trị 12bit
		  }

		  uint8_t coolant_warning = (temp >= TEMP_THRESHOLD);
		  if (coolant_warning) HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);
		  else HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);

		  uint8_t lm35_val_byte = (uint8_t)temp;

		  send_packet(ID_COOLANT, &lm35_val_byte, 1);
		  last_coolant_send  = HAL_GetTick();
	  }

	  //------------------------------------------------------------
	  // Block 4: rotary encoder điều khiển LED4-7
	  encoder_counter = (int16_t)__HAL_TIM_GET_COUNTER(&htim4);

	  if (encoder_counter != last_encoder_counter) {					// chỉ xử lý logic và gửi tín hiệu nếu có thay đổi
		  if (encoder_counter > last_encoder_counter) LED_idx++;
		  else LED_idx--;

		  if (LED_idx > 4) LED_idx = 4;
		  if (LED_idx < 1) LED_idx = 1;

		  uint8_t gear_pos = LED_idx;
		  Encoder_LEDS_Iterate(LED_idx);

		  send_packet(ID_GEAR, &gear_pos, 1);
		  last_gear_pos = gear_pos;
		  last_encoder_counter = encoder_counter;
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_3;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 100000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 0;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 65535;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_Encoder_InitTypeDef sConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 3;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 65535;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  sConfig.EncoderMode = TIM_ENCODERMODE_TI12;
  sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC1Filter = 10;
  sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC2Filter = 10;
  if (HAL_TIM_Encoder_Init(&htim4, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0|GPIO_PIN_2, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pins : PA0 PA2 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 PB1 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PB12 PB13 PB14 PB15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PB8 */
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure I2C Debug LED: PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void LED2_Brightness(uint8_t step) {
	uint32_t ARR_val = 65535;						// auto-reload register
	uint32_t CRR_val = 0;

	switch(step) {
	case 0:
		CRR_val = 0;								// đèn tắt
		break;
	case 1:
		CRR_val = ARR_val/8;						// đèn thường
		break;
	case 2:
		CRR_val = ARR_val;							// đèn pha
		break;
	}

	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, CRR_val);					// thiết lập duty-cycle PWM
}

uint8_t get_lowbeam_status() {
	return (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == 0);
}

uint8_t get_highbeam_status() {
	return (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == 0);
}

void Encoder_LEDS_Iterate(uint8_t idx) {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);
	if (idx >= 1 && idx <= 4) {
		HAL_GPIO_WritePin(led_ports[idx - 1], led_pins[idx - 1], GPIO_PIN_SET);
	}
}

uint8_t calculate_checksum(uint8_t *data, uint8_t len) {
	uint8_t checksum = 0;
	for (int i = 0; i < len; i++) {
		checksum ^= data[i];
	}
	return checksum;
}

void send_packet(uint8_t id, uint8_t *data, uint8_t len) {
	if (len > 3) return;
	tx_buff[0] = SOF;
	tx_buff[1] = id;
	tx_buff[2] = sequence_number++;

	// Truyền giá trị len từ mảng data vào tx_buff[3], [4], [5]...
	for (uint8_t i = 0; i < len; i++) {
		tx_buff[3 + i] = data[i];
	}

	// Gán các byte còn lại = 0
	for (uint8_t i = len; i < 3; i++) {
		tx_buff[3 + i] = 0;
	}

	tx_buff[6] = calculate_checksum(tx_buff, 6);
	tx_buff[7] = EOF;
	HAL_UART_Transmit(&huart1, tx_buff, 8, 100);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
	if (GPIO_Pin == GPIO_PIN_8) {
		seatbelt_flag = 1;
	}
}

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
