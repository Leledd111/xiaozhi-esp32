#ifndef __LAMP_CONTROLLER_H__
#define __LAMP_CONTROLLER_H__

#include <driver/gpio.h>
#include "mcp_server.h"


class LampController {
private:
    bool power_ = false;
    gpio_num_t gpio_num_;

    bool SetPower(bool on) {
        if (gpio_set_level(gpio_num_, on) != ESP_OK) {
            throw std::runtime_error("Failed to set lamp GPIO");
        }
        power_ = on;
        return true;
    }

public:
    LampController(gpio_num_t gpio_num, const std::string& name = "lamp") : gpio_num_(gpio_num) {
        gpio_config_t config = {
            .pin_bit_mask = (1ULL << gpio_num_),
            .mode = GPIO_MODE_OUTPUT,
            .pull_up_en = GPIO_PULLUP_DISABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_DISABLE,
        };
        ESP_ERROR_CHECK(gpio_config(&config));
        ESP_ERROR_CHECK(gpio_set_level(gpio_num_, 0));

        auto& mcp_server = McpServer::GetInstance();
        mcp_server.AddTool("self.lamp.get_state", "Get the power state of the " + name, PropertyList(), [this](const PropertyList& properties) -> ReturnValue {
            return power_ ? "{\"power\": true}" : "{\"power\": false}";
        });

        mcp_server.AddTool("self.lamp.turn_on", "Turn on the " + name, PropertyList(), [this](const PropertyList& properties) -> ReturnValue {
            return SetPower(true);
        });

        mcp_server.AddTool("self.lamp.turn_off", "Turn off the " + name, PropertyList(), [this](const PropertyList& properties) -> ReturnValue {
            return SetPower(false);
        });
    }
};


#endif // __LAMP_CONTROLLER_H__
