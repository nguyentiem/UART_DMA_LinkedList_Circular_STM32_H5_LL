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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "log.h"
#include <stddef.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define UART3_DMA_RX_CHANNEL        LL_DMA_CHANNEL_3
#define UART3_DMA_TX_CHANNEL        LL_DMA_CHANNEL_4

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile uint8_t uart3_rx_dma_buffer[UART3_RX_DMA_BUFFER_SIZE];
static uint16_t uart3_rx_read_pos;
static LL_DMA_LinkNodeTypeDef uart3_rx_dma_node __attribute__((aligned(32)));

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
static void MX_GPIO_Init(void);
static void MX_GPDMA1_Init(void);
static void MX_ICACHE_Init(void);
static void MX_USART3_UART_Init(void);
/* USER CODE BEGIN PFP */
static void UART3_DMA_ConfigRxCircular(void);
static void UART3_DMA_ConfigTxNormal(void);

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

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* System interrupt init*/
  NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

  /* SysTick_IRQn interrupt configuration */
  NVIC_SetPriority(SysTick_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),15, 0));

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_GPDMA1_Init();
  MX_ICACHE_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
  log_init();
  log_println("UART3 DMA ready");
  UART3_DMA_StartRx();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    UART3_DMA_PollRxLog();
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  LL_FLASH_SetLatency(LL_FLASH_LATENCY_1);
  while(LL_FLASH_GetLatency()!= LL_FLASH_LATENCY_1)
  {
  }

  LL_PWR_SetRegulVoltageScaling(LL_PWR_REGU_VOLTAGE_SCALE3);
  while (LL_PWR_IsActiveFlag_VOS() == 0)
  {
  }
  LL_RCC_HSI_Enable();

   /* Wait till HSI is ready */
  while(LL_RCC_HSI_IsReady() != 1)
  {
  }

  LL_RCC_HSI_SetCalibTrimming(64);
  LL_RCC_HSI_SetDivider(LL_RCC_HSI_DIV_2);
  LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_HSI);

   /* Wait till System clock is ready */
  while(LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_HSI)
  {
  }

  LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);
  LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_1);
  LL_RCC_SetAPB2Prescaler(LL_RCC_APB2_DIV_1);
  LL_RCC_SetAPB3Prescaler(LL_RCC_APB3_DIV_1);

  LL_Init1msTick(32000000);

  LL_SetSystemCoreClock(32000000);
}

/**
  * @brief GPDMA1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPDMA1_Init(void)
{

  /* USER CODE BEGIN GPDMA1_Init 0 */

  /* USER CODE END GPDMA1_Init 0 */

  LL_DMA_InitTypeDef DMA_InitStruct = {0};
  LL_DMA_InitLinkedListTypeDef DMA_InitLinkedListStruct = {0};

  /* Peripheral clock enable */
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPDMA1);

  /* GPDMA1 interrupt Init */
  NVIC_SetPriority(GPDMA1_Channel3_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),0, 0));
  NVIC_EnableIRQ(GPDMA1_Channel3_IRQn);
  NVIC_SetPriority(GPDMA1_Channel4_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),0, 0));
  NVIC_EnableIRQ(GPDMA1_Channel4_IRQn);

  /* USER CODE BEGIN GPDMA1_Init 1 */

  /* USER CODE END GPDMA1_Init 1 */
  DMA_InitStruct.SrcAddress = 0x00000000U;
  DMA_InitStruct.DestAddress = 0x00000000U;
  DMA_InitStruct.Direction = LL_DMA_DIRECTION_MEMORY_TO_MEMORY;
  DMA_InitStruct.BlkHWRequest = LL_DMA_HWREQUEST_SINGLEBURST;
  DMA_InitStruct.DataAlignment = LL_DMA_DATA_ALIGN_ZEROPADD;
  DMA_InitStruct.SrcBurstLength = 1;
  DMA_InitStruct.DestBurstLength = 1;
  DMA_InitStruct.SrcDataWidth = LL_DMA_SRC_DATAWIDTH_BYTE;
  DMA_InitStruct.DestDataWidth = LL_DMA_DEST_DATAWIDTH_BYTE;
  DMA_InitStruct.SrcIncMode = LL_DMA_SRC_FIXED;
  DMA_InitStruct.DestIncMode = LL_DMA_DEST_FIXED;
  DMA_InitStruct.Priority = LL_DMA_LOW_PRIORITY_LOW_WEIGHT;
  DMA_InitStruct.BlkDataLength = 0x00000000U;
  DMA_InitStruct.TriggerMode = LL_DMA_TRIGM_BLK_TRANSFER;
  DMA_InitStruct.TriggerPolarity = LL_DMA_TRIG_POLARITY_MASKED;
  DMA_InitStruct.TriggerSelection = 0x00000000U;
  DMA_InitStruct.TransferEventMode = LL_DMA_TCEM_BLK_TRANSFER;
  DMA_InitStruct.Mode = LL_DMA_NORMAL;
  DMA_InitStruct.SrcAllocatedPort = LL_DMA_SRC_ALLOCATED_PORT0;
  DMA_InitStruct.DestAllocatedPort = LL_DMA_DEST_ALLOCATED_PORT0;
  DMA_InitStruct.LinkAllocatedPort = LL_DMA_LINK_ALLOCATED_PORT1;
  DMA_InitStruct.LinkStepMode = LL_DMA_LSM_FULL_EXECUTION;
  DMA_InitStruct.LinkedListBaseAddr = 0x00000000U;
  DMA_InitStruct.LinkedListAddrOffset = 0x00000000U;

  LL_DMA_Init(GPDMA1, LL_DMA_CHANNEL_4, &DMA_InitStruct);
  DMA_InitLinkedListStruct.Priority = LL_DMA_LOW_PRIORITY_LOW_WEIGHT;
  DMA_InitLinkedListStruct.LinkStepMode = LL_DMA_LSM_FULL_EXECUTION;
  DMA_InitLinkedListStruct.LinkAllocatedPort = LL_DMA_LINK_ALLOCATED_PORT0;
  DMA_InitLinkedListStruct.TransferEventMode = LL_DMA_TCEM_LAST_LLITEM_TRANSFER;
  LL_DMA_List_Init(GPDMA1, LL_DMA_CHANNEL_3, &DMA_InitLinkedListStruct);
  /* USER CODE BEGIN GPDMA1_Init 2 */
  UART3_DMA_ConfigRxCircular();
  UART3_DMA_ConfigTxNormal();

  /* USER CODE END GPDMA1_Init 2 */

}

/**
  * @brief ICACHE Initialization Function
  * @param None
  * @retval None
  */
static void MX_ICACHE_Init(void)
{

  /* USER CODE BEGIN ICACHE_Init 0 */

  /* USER CODE END ICACHE_Init 0 */

  /* USER CODE BEGIN ICACHE_Init 1 */

  /* USER CODE END ICACHE_Init 1 */

  /** Enable instruction cache in 1-way (direct mapped cache)
  */
  LL_ICACHE_SetMode(LL_ICACHE_1WAY);
  LL_ICACHE_Enable();
  /* USER CODE BEGIN ICACHE_Init 2 */

  /* USER CODE END ICACHE_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  LL_USART_InitTypeDef USART_InitStruct = {0};

  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};

  LL_RCC_SetUSARTClockSource(LL_RCC_USART3_CLKSOURCE_PCLK1);

  /* Peripheral clock enable */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART3);

  LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_GPIOB);
  /**USART3 GPIO Configuration
  PB1   ------> USART3_RX
  PB10   ------> USART3_TX
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_1|LL_GPIO_PIN_10;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_7;
  LL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  USART_InitStruct.PrescalerValue = LL_USART_PRESCALER_DIV1;
  USART_InitStruct.BaudRate = 115200;
  USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
  USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
  USART_InitStruct.Parity = LL_USART_PARITY_NONE;
  USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
  USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
  USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
  LL_USART_Init(USART3, &USART_InitStruct);
  LL_USART_SetTXFIFOThreshold(USART3, LL_USART_FIFOTHRESHOLD_1_8);
  LL_USART_SetRXFIFOThreshold(USART3, LL_USART_FIFOTHRESHOLD_1_8);
  LL_USART_DisableFIFO(USART3);
  LL_USART_ConfigAsyncMode(USART3);
  LL_USART_Enable(USART3);
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_GPIOB);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
static void UART3_DMA_ConfigRxCircular(void)
{
  LL_DMA_InitTypeDef DMA_InitStruct = {0};
  LL_DMA_InitNodeTypeDef DMA_NodeInitStruct = {0};
  const uint32_t rx_node_addr = (uint32_t)&uart3_rx_dma_node;
  const uint32_t rx_node_update = LL_DMA_UPDATE_CTR1 | LL_DMA_UPDATE_CTR2 |
                                  LL_DMA_UPDATE_CBR1 | LL_DMA_UPDATE_CSAR |
                                  LL_DMA_UPDATE_CDAR | LL_DMA_UPDATE_CLLR;

  DMA_InitStruct.SrcAddress = (uint32_t)&USART3->RDR;
  DMA_InitStruct.DestAddress = (uint32_t)uart3_rx_dma_buffer;
  DMA_InitStruct.Direction = LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
  DMA_InitStruct.BlkHWRequest = LL_DMA_HWREQUEST_SINGLEBURST;
  DMA_InitStruct.DataAlignment = LL_DMA_DATA_ALIGN_ZEROPADD;
  DMA_InitStruct.SrcBurstLength = 1U;
  DMA_InitStruct.DestBurstLength = 1U;
  DMA_InitStruct.SrcDataWidth = LL_DMA_SRC_DATAWIDTH_BYTE;
  DMA_InitStruct.DestDataWidth = LL_DMA_DEST_DATAWIDTH_BYTE;
  DMA_InitStruct.SrcIncMode = LL_DMA_SRC_FIXED;
  DMA_InitStruct.DestIncMode = LL_DMA_DEST_INCREMENT;
  DMA_InitStruct.Priority = LL_DMA_HIGH_PRIORITY;
  DMA_InitStruct.BlkDataLength = UART3_RX_DMA_BUFFER_SIZE;
  DMA_InitStruct.TriggerMode = LL_DMA_TRIGM_BLK_TRANSFER;
  DMA_InitStruct.TriggerPolarity = LL_DMA_TRIG_POLARITY_MASKED;
  DMA_InitStruct.TriggerSelection = 0x00000000U;
  DMA_InitStruct.Request = LL_GPDMA1_REQUEST_USART3_RX;
  DMA_InitStruct.TransferEventMode = LL_DMA_TCEM_BLK_TRANSFER;
  DMA_InitStruct.Mode = LL_DMA_NORMAL;
  DMA_InitStruct.SrcAllocatedPort = LL_DMA_SRC_ALLOCATED_PORT0;
  DMA_InitStruct.DestAllocatedPort = LL_DMA_DEST_ALLOCATED_PORT0;
  DMA_InitStruct.LinkAllocatedPort = LL_DMA_LINK_ALLOCATED_PORT0;
  DMA_InitStruct.LinkStepMode = LL_DMA_LSM_FULL_EXECUTION;
  DMA_InitStruct.LinkedListBaseAddr = rx_node_addr & 0xFFFF0000U;
  DMA_InitStruct.LinkedListAddrOffset = rx_node_addr & DMA_CLLR_LA;
  LL_DMA_Init(GPDMA1, UART3_DMA_RX_CHANNEL, &DMA_InitStruct);
  LL_DMA_ConfigLinkUpdate(GPDMA1, UART3_DMA_RX_CHANNEL, rx_node_update, rx_node_addr & DMA_CLLR_LA);

  LL_DMA_NodeStructInit(&DMA_NodeInitStruct);
  DMA_NodeInitStruct.SrcAddress = (uint32_t)&USART3->RDR;
  DMA_NodeInitStruct.DestAddress = (uint32_t)uart3_rx_dma_buffer;
  DMA_NodeInitStruct.Direction = LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
  DMA_NodeInitStruct.BlkHWRequest = LL_DMA_HWREQUEST_SINGLEBURST;
  DMA_NodeInitStruct.DataAlignment = LL_DMA_DATA_ALIGN_ZEROPADD;
  DMA_NodeInitStruct.SrcBurstLength = 1U;
  DMA_NodeInitStruct.DestBurstLength = 1U;
  DMA_NodeInitStruct.SrcDataWidth = LL_DMA_SRC_DATAWIDTH_BYTE;
  DMA_NodeInitStruct.DestDataWidth = LL_DMA_DEST_DATAWIDTH_BYTE;
  DMA_NodeInitStruct.SrcIncMode = LL_DMA_SRC_FIXED;
  DMA_NodeInitStruct.DestIncMode = LL_DMA_DEST_INCREMENT;
  DMA_NodeInitStruct.BlkDataLength = UART3_RX_DMA_BUFFER_SIZE;
  DMA_NodeInitStruct.TriggerMode = LL_DMA_TRIGM_BLK_TRANSFER;
  DMA_NodeInitStruct.TriggerPolarity = LL_DMA_TRIG_POLARITY_MASKED;
  DMA_NodeInitStruct.TriggerSelection = 0x00000000U;
  DMA_NodeInitStruct.Request = LL_GPDMA1_REQUEST_USART3_RX;
  DMA_NodeInitStruct.TransferEventMode = LL_DMA_TCEM_BLK_TRANSFER;
  DMA_NodeInitStruct.Mode = LL_DMA_NORMAL;
  DMA_NodeInitStruct.UpdateRegisters = rx_node_update;
  DMA_NodeInitStruct.NodeType = LL_DMA_GPDMA_LINEAR_NODE;
  LL_DMA_CreateLinkNode(&DMA_NodeInitStruct, &uart3_rx_dma_node);
  LL_DMA_ConnectLinkNode(&uart3_rx_dma_node, LL_DMA_CLLR_OFFSET5,
                         &uart3_rx_dma_node, LL_DMA_CLLR_OFFSET5);
}

static void UART3_DMA_ConfigTxNormal(void)
{
  LL_DMA_InitTypeDef DMA_InitStruct = {0};

  DMA_InitStruct.SrcAddress = 0x00000000U;
  DMA_InitStruct.DestAddress = (uint32_t)&USART3->TDR;
  DMA_InitStruct.Direction = LL_DMA_DIRECTION_MEMORY_TO_PERIPH;
  DMA_InitStruct.BlkHWRequest = LL_DMA_HWREQUEST_SINGLEBURST;
  DMA_InitStruct.DataAlignment = LL_DMA_DATA_ALIGN_ZEROPADD;
  DMA_InitStruct.SrcBurstLength = 1U;
  DMA_InitStruct.DestBurstLength = 1U;
  DMA_InitStruct.SrcDataWidth = LL_DMA_SRC_DATAWIDTH_BYTE;
  DMA_InitStruct.DestDataWidth = LL_DMA_DEST_DATAWIDTH_BYTE;
  DMA_InitStruct.SrcIncMode = LL_DMA_SRC_INCREMENT;
  DMA_InitStruct.DestIncMode = LL_DMA_DEST_FIXED;
  DMA_InitStruct.Priority = LL_DMA_LOW_PRIORITY_LOW_WEIGHT;
  DMA_InitStruct.BlkDataLength = 0x00000000U;
  DMA_InitStruct.TriggerMode = LL_DMA_TRIGM_BLK_TRANSFER;
  DMA_InitStruct.TriggerPolarity = LL_DMA_TRIG_POLARITY_MASKED;
  DMA_InitStruct.TriggerSelection = 0x00000000U;
  DMA_InitStruct.Request = LL_GPDMA1_REQUEST_USART3_TX;
  DMA_InitStruct.TransferEventMode = LL_DMA_TCEM_BLK_TRANSFER;
  DMA_InitStruct.Mode = LL_DMA_NORMAL;
  DMA_InitStruct.SrcAllocatedPort = LL_DMA_SRC_ALLOCATED_PORT0;
  DMA_InitStruct.DestAllocatedPort = LL_DMA_DEST_ALLOCATED_PORT0;
  DMA_InitStruct.LinkAllocatedPort = LL_DMA_LINK_ALLOCATED_PORT0;
  DMA_InitStruct.LinkStepMode = LL_DMA_LSM_FULL_EXECUTION;
  DMA_InitStruct.LinkedListBaseAddr = 0x00000000U;
  DMA_InitStruct.LinkedListAddrOffset = 0x00000000U;
  LL_DMA_Init(GPDMA1, UART3_DMA_TX_CHANNEL, &DMA_InitStruct);

  LL_DMA_EnableIT_TC(GPDMA1, UART3_DMA_TX_CHANNEL);
  LL_DMA_EnableIT_DTE(GPDMA1, UART3_DMA_TX_CHANNEL);
  LL_DMA_EnableIT_ULE(GPDMA1, UART3_DMA_TX_CHANNEL);
}

void UART3_DMA_StartRx(void)
{
  uart3_rx_read_pos = 0U;
  LL_DMA_ClearFlag_TC(GPDMA1, UART3_DMA_RX_CHANNEL);
  LL_DMA_ClearFlag_HT(GPDMA1, UART3_DMA_RX_CHANNEL);
  LL_DMA_ClearFlag_DTE(GPDMA1, UART3_DMA_RX_CHANNEL);
  LL_DMA_ClearFlag_ULE(GPDMA1, UART3_DMA_RX_CHANNEL);
  LL_DMA_ClearFlag_USE(GPDMA1, UART3_DMA_RX_CHANNEL);
  LL_DMA_ClearFlag_TO(GPDMA1, UART3_DMA_RX_CHANNEL);
  LL_DMA_EnableChannel(GPDMA1, UART3_DMA_RX_CHANNEL);
  LL_USART_EnableDMAReq_RX(USART3);
}

uint16_t UART3_DMA_RxWritePos(void)
{
  return (uint16_t)((UART3_RX_DMA_BUFFER_SIZE -
                    LL_DMA_GetBlkDataLength(GPDMA1, UART3_DMA_RX_CHANNEL)) &
                   (UART3_RX_DMA_BUFFER_SIZE - 1U));
}

uint16_t UART3_DMA_RxAvailable(void)
{
  const uint16_t write_pos = UART3_DMA_RxWritePos();

  if (write_pos >= uart3_rx_read_pos)
  {
    return write_pos - uart3_rx_read_pos;
  }

  return (UART3_RX_DMA_BUFFER_SIZE - uart3_rx_read_pos) + write_pos;
}

uint32_t UART3_DMA_ReadByte(uint8_t *byte)
{
  return UART3_DMA_ReadByteWithIndex(byte, NULL);
}

uint32_t UART3_DMA_ReadByteWithIndex(uint8_t *byte, uint16_t *index)
{
  if ((byte == NULL) || (UART3_DMA_RxAvailable() == 0U))
  {
    return 0U;
  }

  if (index != NULL)
  {
    *index = uart3_rx_read_pos;
  }

  *byte = uart3_rx_dma_buffer[uart3_rx_read_pos];
  uart3_rx_read_pos = (uint16_t)((uart3_rx_read_pos + 1U) & (UART3_RX_DMA_BUFFER_SIZE - 1U));

  return 1U;
}

void UART3_DMA_PollRxLog(void)
{
  uint8_t byte;
  uint16_t index;

  while (UART3_DMA_ReadByteWithIndex(&byte, &index) != 0U)
  {
    log_printf("RX[%03u] = 0x%02X\r\n", index, byte);
  }
}

uint32_t UART3_DMA_TxIsBusy(void)
{
  return LL_DMA_IsEnabledChannel(GPDMA1, UART3_DMA_TX_CHANNEL);
}

uint32_t UART3_DMA_Transmit(const uint8_t *data, uint16_t length)
{
  if ((data == NULL) || (length == 0U) || (UART3_DMA_TxIsBusy() != 0U))
  {
    return 0U;
  }

  LL_DMA_ClearFlag_TC(GPDMA1, UART3_DMA_TX_CHANNEL);
  LL_DMA_ClearFlag_HT(GPDMA1, UART3_DMA_TX_CHANNEL);
  LL_DMA_ClearFlag_DTE(GPDMA1, UART3_DMA_TX_CHANNEL);
  LL_DMA_ClearFlag_ULE(GPDMA1, UART3_DMA_TX_CHANNEL);
  LL_DMA_ClearFlag_USE(GPDMA1, UART3_DMA_TX_CHANNEL);
  LL_DMA_ClearFlag_TO(GPDMA1, UART3_DMA_TX_CHANNEL);

  LL_DMA_SetSrcAddress(GPDMA1, UART3_DMA_TX_CHANNEL, (uint32_t)data);
  LL_DMA_SetDestAddress(GPDMA1, UART3_DMA_TX_CHANNEL, (uint32_t)&USART3->TDR);
  LL_DMA_SetBlkDataLength(GPDMA1, UART3_DMA_TX_CHANNEL, length);

  log_printf("TX bytes (%u):", length);
  for (uint16_t i = 0U; i < length; i++)
  {
    log_printf(" %02X", data[i]);
  }
  log_println("");

  LL_USART_EnableDMAReq_TX(USART3);
  LL_DMA_EnableChannel(GPDMA1, UART3_DMA_TX_CHANNEL);

  return 1U;
}

/* USER CODE END 4 */

 /* MPU Configuration */

void MPU_Config(void)
{

  /* Disables the MPU */
  LL_MPU_Disable();

  /** Initializes and configures the Region 0 and the memory to be protected
  */
  LL_MPU_ConfigRegion(LL_MPU_REGION_NUMBER0, LL_MPU_REGION_ALL_RO|LL_MPU_INSTRUCTION_ACCESS_DISABLE|LL_MPU_ACCESS_NOT_SHAREABLE, LL_MPU_ATTRIBUTES_NUMBER0, 0x08FFF000, 0x08FFFFFF);
  LL_MPU_EnableRegion(LL_MPU_REGION_NUMBER0);

  /** Initializes and configures the Attribute 0 and the memory to be protected
  */
  LL_MPU_ConfigAttributes(LL_MPU_ATTRIBUTES_NUMBER0, LL_MPU_NOT_CACHEABLE);
  /* Enables the MPU */
  LL_MPU_Enable(LL_MPU_CTRL_PRIVILEGED_DEFAULT);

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
