#pragma once

/*
  Communication Process:
  MCU=> low - 18ms, high - 20-40us
  DHT=> low - 80us, high - 80us
     => low - 50us (seperator), high - 28us/70us (1 bit data)
     => repeats prev and ends with seperator
  whilee, 28us represents '0' and 70us represents '1'
 */

#include "esp_log.h" 
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "stdio.h"
#include "driver/gpio.h"


#include "DHT11.h"
#include "log.h"

// Writing 1 to these address toggles HIGH and LOW
#define GPIO_highReg (volatile uint32_t *)0x3FF44008 // w1ts
#define GPIO_lowReg (volatile uint32_t *)0x3FF4400C  // w1tc
// Writing 1 to these addresses enables and disables the pin
#define enable_Reg (volatile uint32_t *)0x3FF44024 // enable w1ts
#define disableReg (volatile uint32_t *)0x3FF44028 // enable w1tc
// The input register for reading only
#define GPIO_inputReg (volatile uint32_t *)0x3FF4403C

