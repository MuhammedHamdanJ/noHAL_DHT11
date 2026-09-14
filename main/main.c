/*
  Communication Process:
  MCU=> low - 18ms, high - 20-40us
  DHT=> low - 80us, high - 80us
     => low - 50us (seperator), high - 28us/70us (1 bit data)
     => repeats prev and ends with seperator
  whilee, 28us represents '0' and 70us represents '1'
 */
#include "main.h"

void app_main(void) {
  log_queue = xQueueCreate(10, 128);
  xTaskCreatePinnedToCore(log_task, "LOGGER", 2048, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(DHT11_Task, "DHT11_DRIVER", 2048, NULL, 2, NULL, 1);
}
