# ESP32 DHT11 Driver

## Introduction
A DHT11 driver written using direct ESP32 GPIO register manipulation, with ESP-IDF used only for system/runtime functionality such as FreeRTOS, logging, and timing.
## DEMO

TODO

## Architecture
This  

```
     input signal to display, using TIM3 PWM for demo
                           ↓
     TIM2 (10kHz TRGO) →  ADC1 
                           ↓
           DMA2 (circular, 256-sample buffer)
                           ↓
           half/full-complete callback flags
                           ↓
           render_waveform() on SH1106 over IIC
```
 
## Hardware Used
- ESP32-WROOM Devboard
- DHT11 Temperature and Humidity Sensor

## Build,Flash and monitor
 
Requires Espressif's ESP-IDF tools (idf.py)
```bash
$ idf.py build
$ idf.py flash
$ idf.py monitor
```
## Debugging

Change port or path as needed.
```bash
CHAAAAaAAANGE THISSSSS
$ ST-LINK_gdbserver -d -p 3333 -cp /opt/stm32cubeclt/STM32CubeProgrammer/bin
#On a different terminal
$ arm-none-eabi-gdb build/oscilloscope.elf
(gdb) target remote localhost:3333
#debug as needed
```

## What I learned
 
I wrote this driver to learn to read datasheets and interface peripheral devices without external libraries available. I originally wanted to have 0 external libraries like freertos or GPIO, however I wanted to learn RTOS concepts as well. Currently the external libraries used are task.h and smphr.h from FreeRTOS, gpio.h, esp_log.h, esp_timer.h
