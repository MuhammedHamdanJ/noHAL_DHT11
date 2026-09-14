#pragma once 

#include "main.h"

#define DHT11_PIN 18
#define DHT11_BIT (1U << DHT11_PIN)

void DHT11_init(void); 
void DHT11_read(void);
void DHT11_Task(void* arg);

extern uint8_t dht11_buffer[5];
