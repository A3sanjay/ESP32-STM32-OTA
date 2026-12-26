// Finite State Machine implementation for Firmware flash procedure
// Completes the entire flash process over UART with the STM32 
// Here are the steps in the process:
// Send "Start OTA" packet
// Wait for device to reset and respond with a "Received" packet
// Send over entire packet with SOF, length, packet, and CRC
// Wait for "Received" packet

// TODO: Integrate Wifi reception into this state machine

#include <cstring>

#include "flash_fsm.h"
#include "uart.h"
#include "flash_binary.h"
#include "crc16.h"

constexpr uint8_t START_MSG_LEN = 10;
constexpr char start_sequence[START_MSG_LEN] = "Start OTA"; // To STM32
constexpr uint8_t RESP_MSG_LEN = 19;
constexpr char response_sequence[RESP_MSG_LEN] = "Ready to start OTA"; // From STM32

bool FlashingFSM::string_equality(const char *str1, uint8_t str1_len, char *str2, uint8_t str2_len) {
    uint8_t min_len = str1_len;
    if (str2_len < min_len) {
        min_len = str2_len;
    }

    for (uint8_t i = 0; i < min_len; i++) {
        if (str1[i] != str2[i]) {
            return false;
        }
    }

    return true;
}

void FlashingFSM::construct_tx_packet(const uint8_t *data_packet, uint8_t data_len, uint8_t *tx_packet, uint8_t tx_len) {
    // Construct the new tx packet
    // Add SOF, length, and CRC to the packet
    if (tx_len < data_len + ADDED_DATA_LEN) {
        return;
    }
    
    tx_packet[0] = sof;
    tx_packet[1] = data_len;
    memcpy(tx_packet + SOF_LEN + LEN_LEN, data_packet, data_len);
    
    uint16_t crc = compute_crc16(tx_packet, data_len + SOF_LEN + LEN_LEN);
    
    // Swap endian-ness of crc before transmission
    crc = (crc << 8) | (crc >> 8);
    memcpy(tx_packet + SOF_LEN + LEN_LEN + data_len, &crc, sizeof(crc));
}

bool FlashingFSM::ota_in_progress() {
    if (flash_state == FLASH_FSM::TRIGGER_START || flash_state == FLASH_FSM::CONFIRM_START || flash_state == FLASH_FSM::TRANSMIT || flash_state == FLASH_FSM::COMPLETE) {
        return true;
    }
    
    return false;
}

// Constructor
FlashingFSM::FlashingFSM() 
    : uart(uart_hw_config{
        .port = UART_NUM_0,
        .rx_pin = GPIO_NUM_20,
        .tx_pin = GPIO_NUM_21,
        .rx_buffer_size = BUFFER_SIZE,
        .tx_buffer_size = BUFFER_SIZE
    }) {
}

// Init function
void FlashingFSM::init() {
    // Init states, objects, and peripherals
    flash_state = FLASH_FSM::IDLE;
    start_ota = false;
    num_bytes_received = 0U;

    start_ota_mutex = xSemaphoreCreateMutexStatic(&start_ota_mutex_buffer);

    uart.init();
}

// Send data over UART bus
void FlashingFSM::run() {
    xSemaphoreTake(start_ota_mutex, portMAX_DELAY);
    bool ota_state = start_ota;
    xSemaphoreGive(start_ota_mutex);

    switch (flash_state) {
        case FLASH_FSM::IDLE: {
            // Start sequence if flag set
            if (ota_state) {
                flash_state = FLASH_FSM::TRIGGER_START;
            }

            break;
        }

        case FLASH_FSM::TRIGGER_START: {
            // Send start command over UART
            const uint8_t *start_seq = reinterpret_cast<const uint8_t *>(start_sequence);
            uint8_t num_tx_bytes = (uint8_t)START_MSG_LEN;

            uint8_t tx_packet[num_tx_bytes + ADDED_DATA_LEN];
            construct_tx_packet(start_seq, num_tx_bytes, tx_packet, sizeof(tx_packet));

            // Send start message over UART as a stream
            uart.tx(tx_packet, sizeof(tx_packet));

            flash_state = FLASH_FSM::CONFIRM_START;

            break;
        }

        case FLASH_FSM::CONFIRM_START: {
            // Check for response
            uint8_t num_rx_bytes = (uint8_t)RESP_MSG_LEN;
            int8_t num_rx_bytes_read;
            uart.rx(response_buffer + num_bytes_received, num_rx_bytes, num_rx_bytes_read);

            if (num_rx_bytes_read > 0) {
                if (num_bytes_received + num_rx_bytes_read < num_rx_bytes) {
                    // Continue reading on next cycle
                    num_bytes_received += num_rx_bytes_read;
                } 
                else {
                    // Parse response
                    char *response = reinterpret_cast<char *>(response_buffer);
                    if (string_equality(response_sequence, RESP_MSG_LEN, response, num_bytes_received)) {
                        num_bytes_received = 0U;
                        flash_state = FLASH_FSM::TRANSMIT;
                    }
                    else {
                        num_bytes_received = 0U;
                        flash_state = FLASH_FSM::IDLE;
                    }
                }
            }
            flash_state = FLASH_FSM::TRANSMIT;
            break;
        }

        case FLASH_FSM::TRANSMIT: {
            // Assemble final packet according to UART protocol
            uint8_t tx_packet[binary_len + ADDED_DATA_LEN];
            construct_tx_packet(binary, binary_len, tx_packet, sizeof(tx_packet));

            // Send binary over UART as a stream
            uart.tx(tx_packet, sizeof(tx_packet));
            flash_state = FLASH_FSM::COMPLETE;

            break;
        }

        case FLASH_FSM::COMPLETE: {
            // Transfer complete
            // TODO: Add confirmation that transfer was receive
            bool complete = true;
            if (complete) {
                flash_state = FLASH_FSM::IDLE;
            }
            
            break;
        }

        default: {
            break;
        }
    }
}

// Getter for OTA sequence progress
bool FlashingFSM::get_ota_state() {
    xSemaphoreTake(start_ota_mutex, portMAX_DELAY);
    bool ota_state = start_ota;
    xSemaphoreGive(start_ota_mutex);

    return ota_state;
}

// Setter to trigger OTA sequence progress
void FlashingFSM::set_ota_state(bool ota_state) {
    // TODO: Support interruption of OTA during the process
    if (ota_in_progress() && !ota_state) {
        return;
    }

    xSemaphoreTake(start_ota_mutex, portMAX_DELAY);
    start_ota = ota_state;
    xSemaphoreGive(start_ota_mutex);
}

// Destructor
FlashingFSM::~FlashingFSM() {
}
