// Header/implementation file for GPIO Management
#pragma once

#include "driver/gpio.h"

#include <cstdint>

constexpr int NUM_GPIOS = GPIO_NUM_MAX;

// Meyer's Singleton GPIO Manager class
class GpioManager {
    private:
        GpioManager() = default;
        ~GpioManager() = default;

        bool gpio_manager[NUM_GPIOS]{};
    public:
        static GpioManager& get_instance() {
            static GpioManager instance;
            return instance;   
        }

        GpioManager(const GpioManager&) = delete;
        GpioManager& operator=(const GpioManager&) = delete;

        bool allocate_gpio(gpio_num_t gpio_num) {
            if (!GPIO_IS_VALID_GPIO(gpio_num) || gpio_manager[gpio_num] || gpio_num == GPIO_NUM_NC) {
                // Pin invalid or already in use
                return false;
            }

            gpio_manager[gpio_num] = true;
            return true;
        }

        void deallocate_gpio(gpio_num_t gpio_num) {
            if (gpio_num == GPIO_NUM_NC) {
                return;
            }

            gpio_manager[gpio_num] = false;
        }
};