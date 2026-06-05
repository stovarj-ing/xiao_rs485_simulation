#include "thingsboard.h"

#include <stdio.h>

#include "esp_event.h"
#include "esp_log.h"
#include "mqtt_client.h"

static const char *TAG = "THINGSBOARD";
static esp_mqtt_client_handle_t s_mqtt_client;
static bool s_connected;

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    switch ((esp_mqtt_event_id_t)event_id) {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "MQTT conectado");
        s_connected = true;
        break;

    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGW(TAG, "MQTT desconectado");
        s_connected = false;
        break;

    case MQTT_EVENT_ERROR:
        ESP_LOGE(TAG, "MQTT error");
        break;

    default:
        break;
    }
}

esp_err_t thingsboard_start(void)
{
    if (s_mqtt_client != NULL) {
        return ESP_OK;
    }

    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = THINGSBOARD_MQTT_URI,
        .credentials = {
            .username = THINGSBOARD_TOKEN,
            .client_id = THINGSBOARD_CLIENT_ID,
        },
    };

    ESP_LOGI(TAG, "Conectando a broker MQTT: %s", THINGSBOARD_MQTT_URI);

    s_mqtt_client = esp_mqtt_client_init(&mqtt_cfg);
    if (s_mqtt_client == NULL) {
        return ESP_FAIL;
    }

    ESP_ERROR_CHECK(esp_mqtt_client_register_event(s_mqtt_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL));
    return esp_mqtt_client_start(s_mqtt_client);
}

bool thingsboard_is_connected(void)
{
    return s_connected;
}

esp_err_t thingsboard_publish_telemetry(const telemetry_t *telemetry)
{
    if (telemetry == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (!s_connected || s_mqtt_client == NULL) {
        ESP_LOGW(TAG, "MQTT no conectado, telemetria descartada");
        return ESP_ERR_INVALID_STATE;
    }

    char payload[96];
    snprintf(payload, sizeof(payload), "{\"temp\":%.2f,\"hum\":%.2f}", telemetry->temp, telemetry->hum);

    ESP_LOGI(TAG, "MQTT TX: %s", payload);
    int msg_id = esp_mqtt_client_publish(
        s_mqtt_client,
        THINGSBOARD_TELEMETRY_TOPIC,
        payload,
        0,
        1,
        0);

    return (msg_id >= 0) ? ESP_OK : ESP_FAIL;
}
