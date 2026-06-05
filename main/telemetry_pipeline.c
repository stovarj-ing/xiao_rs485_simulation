#include "telemetry_pipeline.h"

#include <stdbool.h>

#include "app_config.h"
#include "cJSON.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "rs485_simulator.h"
#include "thingsboard.h"

static const char *TAG = "TELEMETRY";
static QueueHandle_t s_uart_queue;
static QueueHandle_t s_telemetry_queue;

static bool parse_telemetry_json(const char *json, telemetry_t *telemetry)
{
    cJSON *root = cJSON_Parse(json);
    if (root == NULL) {
        ESP_LOGW(TAG, "JSON invalido: %s", json);
        return false;
    }

    cJSON *temp = cJSON_GetObjectItem(root, "temp");
    cJSON *hum = cJSON_GetObjectItem(root, "hum");

    bool valid = cJSON_IsNumber(temp) && cJSON_IsNumber(hum);
    if (valid) {
        telemetry->temp = temp->valuedouble;
        telemetry->hum = hum->valuedouble;
    } else {
        ESP_LOGW(TAG, "JSON sin campos numericos temp/hum");
    }

    cJSON_Delete(root);
    return valid;
}

static void json_parser_task(void *pvParameters)
{
    char rx_data[RS485_RX_BUFFER_SIZE];
    telemetry_t telemetry;

    while (true) {
        if (xQueueReceive(s_uart_queue, rx_data, portMAX_DELAY) != pdTRUE) {
            continue;
        }

        if (!parse_telemetry_json(rx_data, &telemetry)) {
            continue;
        }

        ESP_LOGI(TAG, "Datos parseados temp=%.2f hum=%.2f", telemetry.temp, telemetry.hum);
        if (xQueueSend(s_telemetry_queue, &telemetry, pdMS_TO_TICKS(100)) != pdTRUE) {
            ESP_LOGW(TAG, "Cola de telemetria llena, dato descartado");
        }
    }
}

static void mqtt_publish_task(void *pvParameters)
{
    telemetry_t telemetry;

    while (true) {
        if (xQueueReceive(s_telemetry_queue, &telemetry, portMAX_DELAY) == pdTRUE) {
            thingsboard_publish_telemetry(&telemetry);
        }
    }
}

esp_err_t telemetry_pipeline_start(void)
{
    s_uart_queue = xQueueCreate(10, sizeof(char[RS485_RX_BUFFER_SIZE]));
    s_telemetry_queue = xQueueCreate(10, sizeof(telemetry_t));

    if (s_uart_queue == NULL || s_telemetry_queue == NULL) {
        return ESP_ERR_NO_MEM;
    }

    ESP_ERROR_CHECK(rs485_simulator_start(s_uart_queue));

    xTaskCreate(json_parser_task, "json_parser", 4096, NULL, 5, NULL);
    xTaskCreate(mqtt_publish_task, "mqtt_publish", 4096, NULL, 5, NULL);
    return ESP_OK;
}
