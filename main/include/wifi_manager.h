#pragma once

#include "esp_err.h"

typedef void (*wifi_connected_cb_t)(void);

esp_err_t wifi_manager_start(wifi_connected_cb_t connected_cb);
