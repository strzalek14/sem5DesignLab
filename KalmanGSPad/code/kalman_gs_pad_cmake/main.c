/**
  ******************************************************************************
  * file           : main.c
  * brief          : Main program body
  *                  main() calls the target system initialization, then calls the example entry point.
  ******************************************************************************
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "analog.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/
/* @user: configure the delay in milliseconds between 2 loop rounds */
#define EXAMPLE_LOOP_DELAY_MS 100U

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private functions prototype -----------------------------------------------*/

static volatile uint8_t  edge_pending = 0;
static volatile uint32_t edge_time = 0;
static uint8_t pad_enabled = 1;

// call this from the PB10 EXTI callback
void onoff_isr(void)
{
    edge_time = HAL_GetTick();
    edge_pending = 1;
}

static void onoff_exti_cb(hal_exti_handle_t *hexti, hal_exti_trigger_t trigger)
{
    STM32_UNUSED(hexti);
    STM32_UNUSED(trigger);
    onoff_isr();
}

static void onoff_task(void)
{
    if (edge_pending && (HAL_GetTick() - edge_time) >= 30)
    {
        edge_pending = 0;
        // still low after 30 ms = real press, not bounce
        if (HAL_GPIO_ReadPin(HAL_GPIOB, HAL_GPIO_PIN_10) == HAL_GPIO_PIN_RESET)
        {
            pad_enabled = !pad_enabled;
        }
    }
}

static void error_handler(void);

volatile int  g_fail = 0;
volatile UINT g_usbx_status = 0;

uint16_t raw[AN_COUNT];

int main(void)
{
  if (mx_system_init() != SYSTEM_OK)                  { g_fail = 1; error_handler(); }

  hal_pcd_handle_t *pcd = mx_usb_drd_fs_device_init();
  if (pcd == NULL)                                    { g_fail = 2; error_handler(); }

  g_usbx_status = app_usbx_init();
  if (g_usbx_status != UX_SUCCESS)                    { g_fail = 3; error_handler(); }

  app_usbx_process(); 
  
  if (HAL_PCD_GetState(pcd) != HAL_PCD_STATE_ACTIVE)  { g_fail = 4; error_handler(); }
  if (HAL_PCD_DeviceConnect(pcd) != HAL_OK)           { g_fail = 5; error_handler(); }
  
  Analog_Init();

 // encoder_init();
  if (encoder_init() != 0)                            { g_fail = 6; error_handler(); }

  HAL_EXTI_RegisterTriggerCallback(mx_gpio_default_exti10_gethandle(), &onoff_exti_cb);
  HAL_EXTI_Enable(mx_gpio_default_exti10_gethandle(), HAL_EXTI_MODE_INTERRUPT);

  gamepad_report_t last_report = {0};
  uint32_t next_tick = 0;

  while (1)
  {
    app_usbx_process();
    onoff_task();
    app_usbx_process();                     

    if ((int32_t)(HAL_GetTick() - next_tick) >= 0){
      next_tick = HAL_GetTick() + 5; //hid report sent every 5 ms

      gamepad_report_t now = {0};

      now.report_id = 1;

      Analog_Read_All(raw);

      now.x      = (int8_t)gamepad_map(raw[AN_G1_X], 120, 3980, 127, -127);
      now.y      = (int8_t)gamepad_map(raw[AN_G1_Y], 120, 3980, 127, -127);
      now.z      = (int8_t)gamepad_map(raw[AN_G2_X], 120, 3980, 127, -127);
      now.rx     = (uint8_t)gamepad_map(raw[AN_G2_Y], 120, 3980, 255, 0);
      now.ry     = (uint8_t)gamepad_map(raw[AN_POT0], 0, 4095, 0, 255);
      now.rz     = (uint8_t)gamepad_map(raw[AN_POT1], 0, 4095, 0, 255);
      now.slider = (uint8_t)gamepad_map(raw[AN_POT2], 0, 4095, 0, 255);
      now.buttons = (buttons_debounced() & 0x3F) | encoder_button_bits();
                 
      
      if (!pad_enabled){
        now = (gamepad_report_t){0};
        now.report_id = 1;
        now.rx = 128;
      }

      HAL_GPIO_WritePin(HAL_GPIOA, HAL_GPIO_PIN_5,
                  (pad_enabled || ((HAL_GetTick() / 500) & 1)) ? HAL_GPIO_PIN_SET
                                                               : HAL_GPIO_PIN_RESET);
      volatile UINT g_send_status;   

      g_send_status = gamepad_send(&now);
      if (g_send_status == UX_SUCCESS) { last_report = now; }

    }
  }
}

static void error_handler(void)
{
  while (1)
  {
    HAL_GPIO_WritePin(HAL_GPIOA, HAL_GPIO_PIN_5, HAL_GPIO_PIN_SET);
    HAL_Delay(50);
    HAL_GPIO_WritePin(HAL_GPIOA, HAL_GPIO_PIN_5, HAL_GPIO_PIN_RESET);
    HAL_Delay(2000);
  }
}

void HardFault_Handler(void)
{
  HAL_GPIO_WritePin(HAL_GPIOA, HAL_GPIO_PIN_5, HAL_GPIO_PIN_RESET);
  while (1);
}
