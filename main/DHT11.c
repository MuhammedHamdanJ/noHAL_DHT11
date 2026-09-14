#include "DHT11.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include <stdio.h>

uint8_t dht11_buffer[5] = {0};

static int wait_for_state(uint32_t state, uint32_t timeout_us) {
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

void DHT11_init(void) {
  gpio_config_t dht_conf = {
    .mode = GPIO_MODE_INPUT_OUTPUT_OD,
    .pin_bit_mask = DHT11_BIT,
    .pull_up_en = GPIO_PULLUP_ENABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE
  };
  gpio_config(&dht_conf);
}
char log_msg[128];

void DHT11_read(void) {
  memset(dht11_buffer, 0, 5);
  *enable_Reg = DHT11_BIT;
  *GPIO_lowReg = DHT11_BIT;
  vTaskDelay(pdMS_TO_TICKS(20));
  *GPIO_highReg = DHT11_BIT;
  esp_rom_delay_us(40);
  *disableReg = DHT11_BIT;
  if (wait_for_state(0, 160) == -1) {
    snprintf(log_msg, 128, "DHT took too long to drop low");
    xQueueSendToBack(log_queue, log_msg, 0);
    return;
  }
  if (wait_for_state(1, 160) == -1) {
    snprintf(log_msg, 128, "DHT STAYED LOW");
    xQueueSendToBack(log_queue, log_msg, 0);
    return;
  }
  if (wait_for_state(0, 160) == -1) {
    snprintf(log_msg, 128, "response dropped");
    xQueueSendToBack(log_queue, log_msg, 0);
    return;
  }
  snprintf(log_msg, 128, "Handshake Confirmed, Reading Sensor Data");
  // currently low (1st seperator)
  int data_time = -1;
  for (uint8_t i = 0; i < 40; i++) {
    uint8_t byte = i / 8;
    if (wait_for_state(1, 160) == -1) {
      snprintf(log_msg, 128, "timeout on bit: %d (stayed low in seperator)", i);
      xQueueSendToBack(log_queue, log_msg, 0);
      break;
    }
    data_time = wait_for_state(0, 160);
    if (data_time == -1) {
      snprintf(log_msg, 128, "timeout on bit: %d (stayed high in data)", i);
      xQueueSendToBack(log_queue, log_msg, 0);
      break;
    } /*else if (i == 4) {
      data_time = 0;
    }*/
    dht11_buffer[byte] = dht11_buffer[byte] << 1;
    if (data_time > 40) {
      dht11_buffer[byte] = dht11_buffer[byte] | 1U;
    }
  }
  return;
}

void DHT11_Task(void* arg) {
  DHT11_init();
  while(1) {
    DHT11_read();
    snprintf(log_msg, sizeof(log_msg), "Humidity: %d.%d%% | Temperature: %d.%d°C | Checksum: %d", dht11_buffer[0], dht11_buffer[1], dht11_buffer[2], dht11_buffer[3],dht11_buffer[4]);
    xQueueSendToBack(log_queue, log_msg, 0);
    // Error Checking
    if (((dht11_buffer[0] + dht11_buffer[1] + dht11_buffer[2] + dht11_buffer[3]) - dht11_buffer[4]) != 0) {
    snprintf(log_msg, sizeof(log_msg), "%d", ((dht11_buffer[0] + dht11_buffer[1] + dht11_buffer[2] + dht11_buffer[3]) - dht11_buffer[4]));
    xQueueSendToBack(log_queue, log_msg, 0);
    vTaskDelay(pdMS_TO_TICKS(2500));
    }
  }
}
