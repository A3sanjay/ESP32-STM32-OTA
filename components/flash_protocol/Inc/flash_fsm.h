// Header file for Flashing State Machine
#pragma once

#include <cstdint>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include "flash_fsm_defs.h"
#include "uart.h"

constexpr uint16_t BUFFER_SIZE = 500;

constexpr uint8_t sof = 0xCC;
constexpr uint8_t SOF_LEN = 1;
constexpr uint8_t LEN_LEN = 1;
constexpr uint8_t START_LEN = SOF_LEN + LEN_LEN;
constexpr uint8_t CRC_LEN = 2;
constexpr uint8_t ADDED_DATA_LEN = SOF_LEN + LEN_LEN + CRC_LEN;

class FlashingFSM {
    private:
        Uart uart;

        FLASH_FSM flash_state;
        bool start_ota;
        uint8_t num_bytes_received;
        uint8_t response_buffer[BUFFER_SIZE];

        SemaphoreHandle_t start_ota_mutex;
        StaticSemaphore_t start_ota_mutex_buffer;

        bool string_equality(const char *str1, uint8_t str1_len, char *str2, uint8_t str2_len);
        void construct_tx_packet(const uint8_t *data_packet, uint8_t data_len, uint8_t *tx_packet, uint8_t tx_len);
        bool ota_in_progress();

    public:
        FlashingFSM();
        ~FlashingFSM();
        void init();
        void run();
        bool get_ota_state();
        void set_ota_state(bool ota_state);
};