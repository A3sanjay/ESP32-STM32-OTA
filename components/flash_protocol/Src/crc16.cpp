#include "crc16.h"

constexpr uint16_t divisor = 0x1021;
constexpr uint16_t msb_flag = 0x8000;

uint16_t compute_crc16(const uint8_t *buffer, size_t len) {
    uint16_t crc = 0xFFFF;

    for (size_t i = 0; i < len; i++) {
        crc ^= (uint16_t)buffer[i] << 8;

        for (int bit = 0; bit < 8; bit++) {
            if (crc & msb_flag) {
                crc = (crc << 1) ^ divisor;
            } else {
                crc <<= 1;
            }
        }
    }

    return crc;
}
