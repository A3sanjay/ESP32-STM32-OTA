#include "app_main.h"
#include "flash_fsm.h"

constexpr TickType_t ota_fsm_period_ms = 100;
constexpr TickType_t wifi_ota_period_ms = 10000;

// Function to init OTA FSM
void ota_fsm_init(void *pvParameters) {
    FlashingFSM flashing_fsm = FlashingFSM();
    flashing_fsm.init();

    ota_fsm_task(pvParameters);
}

// Function to start OTA FSM polling
void ota_fsm_task(void *pvParameters) {
    // Wait for signal to start OTA or run periodic action
    TickType_t last_wake = xTaskGetTickCount();
    TickType_t period = pdMS_TO_TICKS(ota_fsm_period_ms);

    FlashingFSM *flashing_fsm = (FlashingFSM *)pvParameters;

    while (true) {
        vTaskDelayUntil(&last_wake, period);
        flashing_fsm->run();
    }
}

void wifi_ota_trigger(void *pvParameters) {
    TickType_t last_wake = xTaskGetTickCount();
    TickType_t period = pdMS_TO_TICKS(wifi_ota_period_ms);

    FlashingFSM *flashing_fsm = (FlashingFSM *)pvParameters;

    while (true) {
        vTaskDelayUntil(&last_wake, period);
        flashing_fsm->set_ota_state(true);
    }
}
