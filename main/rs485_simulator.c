#include "rs485_simulator.h"

#include <string.h>

#include "app_config.h"
#include "board_io.h"
#include "driver/uart.h"
#include "esp_log.h"
#include "freertos/task.h"

static const char *TAG = "RS485";
static QueueHandle_t s_rx_queue;

static esp_err_t rs485_uart_init(void)
{
    const uart_config_t uart_config = {
        .baud_rate = RS485_BAUDRATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };

    ESP_ERROR_CHECK(uart_driver_install(RS485_UART_PORT, 2048, 2048, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(RS485_UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(
        RS485_UART_PORT,
        RS485_TX_PIN,
        RS485_RX_PIN,
        UART_PIN_NO_CHANGE,
        UART_PIN_NO_CHANGE));

    ESP_LOGI(TAG, "UART inicializado en TX=%d, RX=%d, baud=%d",
             RS485_TX_PIN, RS485_RX_PIN, RS485_BAUDRATE);
    return ESP_OK;
}

static void rs485_request_task(void *pvParameters)
{
    const char *request = RS485_REQUEST;

    while (true) {
        ESP_LOGI(TAG, "Enviando peticion: %s", request);

        board_io_set_activity(false);
        board_io_set_rs485_tx(true);
        vTaskDelay(pdMS_TO_TICKS(2));

        uart_write_bytes(RS485_UART_PORT, request, strlen(request));
        uart_wait_tx_done(RS485_UART_PORT, pdMS_TO_TICKS(100));

        board_io_set_rs485_tx(false);
        board_io_set_activity(true);

        vTaskDelay(pdMS_TO_TICKS(RS485_REQUEST_PERIOD_MS));
    }
}

static void rs485_rx_task(void *pvParameters)
{
    char uart_buffer[RS485_RX_BUFFER_SIZE];

    while (true) {
        int len = uart_read_bytes(
            RS485_UART_PORT,
            (uint8_t *)uart_buffer,
            sizeof(uart_buffer) - 1,
            pdMS_TO_TICKS(1000));

        if (len <= 0) {
            continue;
        }

        uart_buffer[len] = '\0';
        ESP_LOGI(TAG, "UART RX: %s", uart_buffer);

        if (xQueueSend(s_rx_queue, uart_buffer, pdMS_TO_TICKS(100)) != pdTRUE) {
            ESP_LOGW(TAG, "Cola RS485 llena, dato descartado");
        }
    }
}

esp_err_t rs485_simulator_start(QueueHandle_t rx_queue)
{
    if (rx_queue == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    s_rx_queue = rx_queue;
    ESP_ERROR_CHECK(rs485_uart_init());

    xTaskCreate(rs485_request_task, "rs485_request", 4096, NULL, 5, NULL);
    xTaskCreate(rs485_rx_task, "rs485_rx", 4096, NULL, 5, NULL);
    return ESP_OK;
}
