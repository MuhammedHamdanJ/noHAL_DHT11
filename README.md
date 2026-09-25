# ESP32 DHT11 Driver

## Introduction
A DHT11 driver written using direct ESP32 GPIO register manipulation, with ESP-IDF used only for system/runtime functionality such as FreeRTOS, logging, and timing.

## DEMO

TODO

## Architecture
The app_main creates two tasks -- the DHT11 task and the Logger task -- and the queue to communicate between them.
- DHT11 Task: Initialises the DHT11 and executes a read once every 2.5s. The data is queued to the logger task.
- Logger Task: The logger initialises and waits on max delay on low priority, This makes sure that it never blocks the time sensitive code of the DHT11.

```
Main
├── DHT11.c
├── DHT11.h
├── log.c
├── log.h
├── main.c
└── main.h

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

## What I learned
 
I wrote this driver to learn to read datasheets and interface peripheral devices without external libraries available. I originally wanted to have 0 external libraries like freertos or gpio.h, however I wanted to learn RTOS concepts as well.

Currently the external libraries used are task.h and queue.h from FreeRTOS and gpio.h, esp_log.h and esp_timer.h from Espressif.
