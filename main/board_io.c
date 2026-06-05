#include "board_io.h"

#include "app_config.h"
#include "driver/gpio.h"

esp_err_t board_io_init(void)
{
    gpio_config_t output_conf = {
        .pin_bit_mask = (1ULL << ACTIVITY_PIN) | (1ULL << RS485_DE_RE_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    esp_err_t err = gpio_config(&output_conf);
    if (err != ESP_OK) {
        return err;
    }

    board_io_set_activity(false);
    board_io_set_rs485_tx(false);
    return ESP_OK;
}

void board_io_set_activity(bool active)
{
    gpio_set_level(ACTIVITY_PIN, active ? ACTIVITY_ON : ACTIVITY_OFF);
}

void board_io_set_rs485_tx(bool enabled)
{
    gpio_set_level(RS485_DE_RE_PIN, enabled ? 1 : 0);
}
