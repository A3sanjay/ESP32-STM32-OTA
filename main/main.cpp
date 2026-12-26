/* ESP32 OTA main file
*/
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "sdkconfig.h"

#include "gpio_manager.h"
#include "app_main.h"
#include "flash_fsm.h"

constexpr uint8_t num_tasks = 10;

// Task list with max of num_tasks
enum class TASKS
{
    OTA_FSM_TASK,
    WIFI_OTA_TASK,
    NUM_TASKS
};

TaskHandle_t task_list[num_tasks];

constexpr uint32_t OTA_FSM_TASK_STACK_SIZE = 4096;
UBaseType_t OTA_FSM_TASK_PRIORITY = 3;
StackType_t ota_fsm_stack[OTA_FSM_TASK_STACK_SIZE];
StaticTask_t ota_fsm_task_buffer;

constexpr uint32_t WIFI_OTA_TASK_STACK_SIZE = 4096;
UBaseType_t WIFI_OTA_TASK_PRIORITY = 4;
StackType_t wifi_ota_stack[WIFI_OTA_TASK_STACK_SIZE];
StaticTask_t wifi_ota_task_buffer;

extern "C" void app_main(void)
{
    /* Perform initializations, start tasks */
    GpioManager::get_instance();
    FlashingFSM flashing_fsm = FlashingFSM();
    flashing_fsm.init();

    // OTA FSM task
    task_list[uint8_t(TASKS::OTA_FSM_TASK)] = xTaskCreateStatic(
                                    ota_fsm_init,
                                    "OTA FSM",
                                    OTA_FSM_TASK_STACK_SIZE,
                                    (void *)(&flashing_fsm),
                                    OTA_FSM_TASK_PRIORITY,
                                    ota_fsm_stack,
                                    &ota_fsm_task_buffer
                                );

    // Wifi OTA task
    task_list[uint8_t(TASKS::WIFI_OTA_TASK)] = xTaskCreateStatic(
                                    wifi_ota_trigger,
                                    "WIFI OTA",
                                    WIFI_OTA_TASK_STACK_SIZE,
                                    (void *)(&flashing_fsm),
                                    WIFI_OTA_TASK_PRIORITY,
                                    wifi_ota_stack,
                                    &wifi_ota_task_buffer
                                );

    while (true) {
        // Basic superloop for housekeeping
    }
}
