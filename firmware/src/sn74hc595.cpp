#include "sn74hc595.hpp"

#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/init.h>

namespace sn74hc595
{

constexpr uint32_t TOGGLE_DELAY_US = 10;

static const struct gpio_dt_spec ser_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, ser), gpios);
static const struct gpio_dt_spec srclk_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, srclk), gpios);
static const struct gpio_dt_spec rclk_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, rclk), gpios);

static void toggle(const struct gpio_dt_spec& pin)
{
    gpio_pin_set_dt(&pin, true);
    k_busy_wait(TOGGLE_DELAY_US);
    gpio_pin_set_dt(&pin, false);
}

void set_output(bool pins[PIN_COUNT])
{
    for (uint32_t i = 0; i < PIN_COUNT; i++)
    {
        gpio_pin_set_dt(&ser_pin, pins[i]);
        k_busy_wait(TOGGLE_DELAY_US);
        toggle(srclk_pin);
    }

    k_busy_wait(TOGGLE_DELAY_US);
    toggle(rclk_pin);
}

void set_all(bool value)
{
    bool output[PIN_COUNT];
    memset(output, value, sizeof(output));
    set_output(output);
}

static int init()
{
    if (!gpio_is_ready_dt(&ser_pin) || !gpio_is_ready_dt(&srclk_pin) || !gpio_is_ready_dt(&rclk_pin))
    {
        printk("GPIO pins not ready\n");
        return 1;
    }

    if (gpio_pin_configure_dt(&ser_pin, GPIO_OUTPUT_HIGH) != 0 || gpio_pin_configure_dt(&srclk_pin, GPIO_OUTPUT_HIGH) != 0 || gpio_pin_configure_dt(&rclk_pin, GPIO_OUTPUT_HIGH) != 0)
    {
        printk("Failed to init GPIO pins");
        return 1;
    }

    return 0;
}

SYS_INIT(init, APPLICATION, 999);

};
