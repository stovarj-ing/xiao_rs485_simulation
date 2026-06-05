#pragma once

#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

esp_err_t rs485_simulator_start(QueueHandle_t rx_queue);
