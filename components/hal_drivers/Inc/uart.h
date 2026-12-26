// Header file for UART driver
#pragma once

#include "driver/uart.h"
#include "driver/gpio.h"

// Default UART definitions
constexpr int UNUSED_PIN = UART_PIN_NO_CHANGE;
constexpr int DEFAULT_BAUD = 115200;
constexpr uart_word_length_t DEFAULT_WORD_LENGTH = UART_DATA_8_BITS;
constexpr uart_stop_bits_t DEFAULT_STOP_BITS = UART_STOP_BITS_1;
constexpr uart_parity_t DEFAULT_PARITY = UART_PARITY_DISABLE;
constexpr uart_hw_flowcontrol_t DEFAULT_FLOW_CTRL = UART_HW_FLOWCTRL_DISABLE;

constexpr uint16_t DEFAULT_BUFFER_SIZE = 2048;

struct uart_hw_config {
    uart_port_t port;
    gpio_num_t rx_pin;
    gpio_num_t tx_pin;
    uint16_t rx_buffer_size;
    uint16_t tx_buffer_size;
};

class Uart {
    private:
        bool uart_ports[UART_NUM_MAX];
        uart_hw_config hw_config;
    public:
        Uart(uart_hw_config hw_config_to_set);
        ~Uart();
        bool init();
        void tx(uint8_t *tx_data, uint8_t length);
        void rx(uint8_t *rx_buffer, uint8_t num_bytes, int8_t &num_bytes_read);
};
