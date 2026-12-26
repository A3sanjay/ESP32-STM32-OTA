// Header file for FreeRTOS task entry points

#pragma once

#include "freertos/FreeRTOS.h"
#include <cstdint>

enum class APP_EVENTS 
{
    TRIGGER_OTA,
    NUM_EVENTS
};

// OTA FSM Task
void ota_fsm_init(void *pvParameters);
void ota_fsm_task(void *pvParameters);

// Wifi OTA Trigger task
void wifi_ota_trigger(void *pvParameters);