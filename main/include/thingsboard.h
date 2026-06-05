#pragma once

#include <stdbool.h>

#include "app_config.h"
#include "esp_err.h"

esp_err_t thingsboard_start(void);
bool thingsboard_is_connected(void);
esp_err_t thingsboard_publish_telemetry(const telemetry_t *telemetry);
