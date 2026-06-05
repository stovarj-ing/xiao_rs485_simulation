#pragma once

#include <stdbool.h>

#include "esp_err.h"

esp_err_t board_io_init(void);
void board_io_set_activity(bool active);
void board_io_set_rs485_tx(bool enabled);
