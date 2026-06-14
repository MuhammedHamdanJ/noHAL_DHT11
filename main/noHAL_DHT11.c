#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdint.h>
// Writing 1 to these address toggles HIGH and LOW
volatile uint32_t *GPIO_highReg = (volatile uint32_t *)0x3FF44008; // w1ts
volatile uint32_t *GPIO_lowReg = (volatile uint32_t *)0x3FF4400C;  // w1tc
// Writing 1 to these addresses enables and disables the pin
volatile uint32_t *enable_Reg = (volatile uint32_t *)0x3FF44024; // enable w1ts
volatile uint32_t *disableReg = (volatile uint32_t *)0x3FF44028; // enable w1tc
// The input register for reading only
volatile uint32_t *GPIO_inputReg = (volatile uint32_t *)0x3FF4403C;

#define DHT11_PIN 18

uint32_t DHT11_BIT = 1ULL << DHT11_PIN;
/*
  Communication Process:
  MCU=> low - 18ms, high - 20-40us
  DHT=> low - 80us, high - 80us
     => low - 50us (seperator), high - 28us/70us (1 bit data)
     => repeats prev and ends with seperator
  whilee, 28us represents '0' and 70us represents '1'
 */

static int wait_for_state(int state, uint32_t timeout_us) {
  uint32_t start = esp_timer_get_time();
  if (state == 1)
    state = DHT11_BIT;
  while ((*GPIO_inputReg & DHT11_BIT) != state) {
    if ((esp_timer_get_time() - start) >= timeout_us) {
      return -1; // Timed out
    }
  }
  return (esp_timer_get_time() - start); // Return time spent waiting
}

void app_main(void) {
  while (1) {
    vTaskDelay(pdMS_TO_TICKS(3000));
    *enable_Reg = DHT11_BIT;
    *GPIO_lowReg = DHT11_BIT;
    vTaskDelay(pdMS_TO_TICKS(20));
    *GPIO_highReg = DHT11_BIT;
    esp_rom_delay_us(40);
    *disableReg = DHT11_BIT;
    if (wait_for_state(0, 160) == -1) {
      ESP_LOGE("main", "DHT took too long to drop low");
      continue;
    }
    if (wait_for_state(1, 160) == -1) {
      ESP_LOGE("main", "DHT STAYED LOW");
      continue;
    }
    if (wait_for_state(0, 160) == -1) {
      ESP_LOGE("Main", "response dropped");
      continue;
    }
    ESP_LOGI("MAIN", "Handshake Confirmed, Reading Sensor Data");
    // currently low (1st seperator)
    uint8_t dht_buf[5] = {0};
    int data_time = -1;
    for (int i = 0; i < 5; i++) {
      for (int bit = 0; bit < 8; bit++) {
        if (wait_for_state(1, 160) == -1) {
          ESP_LOGE("data",
                   "timeout on byte: %d on bit: %d (stayed low in seperator)",
                   i, bit);
          break;
        }
        data_time = wait_for_state(0, 160);
        if (data_time == -1 && i != 4 && bit == 7) {
          ESP_LOGE("data",
                   "timeout on byte: %d on bit: %d (stayed high in data)", i,
                   bit);
          break;
        } else if (i == 4 && bit == 7) {
          data_time = 0;
        }
        dht_buf[i] = dht_buf[i] << 1;
        if (data_time > 40) {
          dht_buf[i] = dht_buf[i] | 1ULL;
        }
      }
    }
    ESP_LOGI("info", "Humidity: %d.%d%% | Temperature: %d.%d°C | Checksum: %d",
             dht_buf[0] / 2, dht_buf[1] / 2, dht_buf[2] / 2, dht_buf[3] / 2,
             dht_buf[4] / 2);
    if (((dht_buf[0] + dht_buf[1] + dht_buf[2] + dht_buf[3]) - dht_buf[4]) !=
        0) {
      ESP_LOGE(
          "test", "%d",
          ((dht_buf[0] + dht_buf[1] + dht_buf[2] + dht_buf[3]) - dht_buf[4]));
    }
  }
}
