// Class-based implementation for UART comms

#include "driver/uart.h"

#include "uart.h"

// Constructor
Uart::Uart(uart_hw_config hw_config_to_set) {
    // Initialize defaults
    for (uint8_t i = 0; i < UART_NUM_MAX; i++) {
        uart_ports[i] = false;
    }

    hw_config.port = hw_config_to_set.port;
    hw_config.rx_pin = hw_config_to_set.rx_pin;
    hw_config.tx_pin = hw_config_to_set.tx_pin;
    hw_config.rx_buffer_size = hw_config_to_set.rx_buffer_size;
    hw_config.tx_buffer_size = hw_config_to_set.tx_buffer_size;
}

// Initialization for UART peripheral
bool Uart::init() {
    uart_config_t uart_config;
    uart_config.baud_rate = DEFAULT_BAUD;
    uart_config.data_bits = DEFAULT_WORD_LENGTH;
    uart_config.parity = DEFAULT_PARITY;
    uart_config.stop_bits = DEFAULT_STOP_BITS;
    uart_config.flow_ctrl = DEFAULT_FLOW_CTRL;

    uart_param_config(hw_config.port, &uart_config);
    uart_set_pin(hw_config.port, hw_config.tx_pin, hw_config.rx_pin, UNUSED_PIN, UNUSED_PIN);
    uart_driver_install(hw_config.port, DEFAULT_BUFFER_SIZE, DEFAULT_BUFFER_SIZE, 0, NULL, 0);

    return true;
}

// Transmit data over UART bus
void Uart::tx(uint8_t *tx_data, uint8_t length) {
    if (tx_data == nullptr) {
        return;
    }

    uart_write_bytes(hw_config.port, (void *)tx_data, (size_t)length);
}

// Receive data over UART bus
void Uart::rx(uint8_t *rx_buffer, uint8_t num_bytes, int8_t &num_bytes_read) {
    // Read requested bytes with no timeout
    int response = uart_read_bytes(hw_config.port, (void *)rx_buffer, (uint32_t)num_bytes, 0U);

    num_bytes_read = response;
}

// Destructor
Uart::~Uart() {
    // Clean up anything that needs to be cleaned up
}
