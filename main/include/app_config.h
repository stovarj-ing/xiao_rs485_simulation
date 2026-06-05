#pragma once

#include "driver/uart.h"

#define APP_WIFI_SSID "Seb"
#define APP_WIFI_PASSWORD "12345678"

#define THINGSBOARD_MQTT_URI "mqtt://10.76.91.156:1883"
#define THINGSBOARD_TOKEN "K8rIsyJp9YQkxGKYlThA"
#define THINGSBOARD_CLIENT_ID "esp32_client"
#define THINGSBOARD_TELEMETRY_TOPIC "v1/devices/me/telemetry"

#define RS485_UART_PORT UART_NUM_1
#define RS485_DE_RE_PIN 2
#define RS485_TX_PIN 22
#define RS485_RX_PIN 23
#define RS485_BAUDRATE 9600
#define RS485_REQUEST "GET_DATA\n"
#define RS485_REQUEST_PERIOD_MS 3000
#define RS485_RX_BUFFER_SIZE 128

#define ACTIVITY_PIN 15
#define ACTIVITY_OFF 0
#define ACTIVITY_ON 1

typedef struct {
    float temp;
    float hum;
} telemetry_t;
