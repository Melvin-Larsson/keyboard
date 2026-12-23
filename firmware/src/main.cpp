#include <stdio.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/devicetree.h>
#include <zephyr/input/input.h>
#include "max17303g.hpp"
#include "dfu.h"

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static const struct gpio_dt_spec caps_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, caps), gpios);

void on_input(struct input_event* event, void *user_data)
{
    if (event->type != INPUT_EV_KEY)
    {
        return;
    }

    printk("Input event %d (%d)\n", event->code, event->type);
}

INPUT_CALLBACK_DEFINE(NULL, on_input, NULL);

void init()
{
    gpio_is_ready_dt(&caps_pin);
    gpio_pin_configure_dt(&caps_pin, GPIO_OUTPUT_HIGH);

    gpio_pin_set_dt(&caps_pin, 1);

    // This will confirm the current image, which should ideally be done last in init
	dfu_init();
}

int main(void)
{
    init();
	return 0;
}
