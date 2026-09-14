#include "log.h"

QueueHandle_t log_queue;

void log_task(void* arg) {
  char msg[128];
  while(1) {
    if (xQueueReceive(log_queue, msg, portMAX_DELAY)) {
      ESP_LOGI("LOG", "%s", msg);
    }
  }
}
