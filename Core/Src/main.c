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
#include "dcmi.h"
#include "dma.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"
#include "fmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32746g_discovery_camera.h"
#include "stm32746g_discovery_sdram.h"
#include <stdio.h>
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
// Point directly to the start of the SDRAM chip (Bank 1)
#define SDRAM_START_ADDR ((uint32_t)0xC0000000)

/*
    Two frame buffers in SDRAM

    VGA RGB565:
    640 x 480 x 2 bytes
    = 614400 bytes
*/

#define FRAME_BUFFER_SIZE   (640 * 480)

uint16_t *frameBufferA =
    (uint16_t *)(SDRAM_START_ADDR);

uint16_t *frameBufferB =
    (uint16_t *)(SDRAM_START_ADDR + 0x00100000);


volatile  uint16_t *captureBuffer;
volatile uint16_t *processBuffer;


volatile uint8_t frame_ready = 0;
uint32_t frame_count = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/*
    Swap capture and processing buffers

    Double pointers are REQUIRED because
    we modify the ORIGINAL pointers.
*/
void SwapBuffers(volatile uint16_t **buf1,
		volatile uint16_t **buf2)
{
	volatile uint16_t *temp;

    temp  = *buf1;
    *buf1 = *buf2;
    *buf2 = temp;
}

/*
    Simple image processing operation

    Inverts first 100000 pixels
*/
void InvertFrame(volatile uint16_t *frame)
{
    for(int i = 0; i < 100000; i++)
    {
        frame[i] = ~frame[i];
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
  MX_DMA_Init();
  MX_DCMI_Init();
  MX_I2C1_Init();
  MX_FMC_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  printf("\r\n--- System Booting ---\r\n");

    // 1. Initialize SDRAM FIRST so memory is ready to receive the camera dump
    if (BSP_SDRAM_Init() != SDRAM_OK) {
        printf("ERROR: SDRAM Init Failed. Check FMC pins and timing.\r\n");
        Error_Handler();
    }
    printf("SUCCESS: SDRAM Initialized at 0xC0000000.\r\n");

    // initialize swap buffers
    captureBuffer = frameBufferA;
    processBuffer = frameBufferB;

    // 2. Initialize Camera (Using QQVGA for a smaller 160x120 test footprint)
    if (BSP_CAMERA_Init(RESOLUTION_R640x480) != CAMERA_OK) {
        printf("ERROR: Camera Init Failed. Check I2C wiring and MCO1 clock.\r\n");
        Error_Handler();
    }
    printf("SUCCESS: Camera Initialized.\r\n");

    // 3. Start DMA Transfer: DCMI -> DMA2_Stream1 -> SDRAM Address
    BSP_CAMERA_ContinuousStart((uint8_t *)captureBuffer);
    printf("SUCCESS: Camera DMA capturing directly to SDRAM.\r\n");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

	  if (frame_ready == 1) {
	      frame_count++;
	      /*
	          Process completed frame
	      */
	      printf("Processing frame %lu\r\n",
	             frame_count);

	      /*
	          Example:
	          Read first pixel from process buffer
	      */
	      printf("First pixel: 0x%04X\r\n",
	             processBuffer[0]);

	      InvertFrame(processBuffer);
	      /*
	          Swap buffers using DOUBLE POINTERS
	      */
	      SwapBuffers(&captureBuffer,
	                  &processBuffer);
          printf("Buffer swap is occurred!\r\n");


	      /*
	          Restart DMA using NEW capture buffer
	      */
	      BSP_CAMERA_ContinuousStart(
	          (uint8_t *)captureBuffer
	      );

	      // Let the camera run for 10 frames to adjust to room lighting, then freeze!
	      if (frame_count == 10) {
	          // 1. Immediately stop the camera and DMA so memory is frozen
	          BSP_CAMERA_Suspend();

	          printf("CAMERA FROZEN! Execute your dump command on Debugger Console (dump binary memory capture.bin 0xC0000000 0xC0096000)\r\n");

	          // 2. Trigger a software breakpoint.
	          // This instantly pauses your IDE debugging session automatically!
	          __BKPT(0);
	      }

	      frame_ready = 0;
	  }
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 10;
  RCC_OscInitStruct.PLL.PLLN = 210;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_HSI, RCC_MCODIV_1);
}

/* USER CODE BEGIN 4 */
// Fires when DMA finishes writing a full frame to the SDRAM
void BSP_CAMERA_FrameEventCallback(void)
{
    frame_ready = 1;
}

// Routes printf() text out through the ST-LINK USB cable
int _write(int file, char *ptr, int len)
{
    HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, HAL_MAX_DELAY);
    return len;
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
