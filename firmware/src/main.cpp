#include <stdio.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/devicetree.h>
#include "dfu.h"

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static const struct gpio_dt_spec caps_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, caps), gpios);
static const struct gpio_dt_spec ser_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, ser), gpios);
static const struct gpio_dt_spec srclk_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, srclk), gpios);
static const struct gpio_dt_spec rclk_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, rclk), gpios);

void init()
{
    gpio_is_ready_dt(&caps_pin);
    gpio_pin_configure_dt(&caps_pin, GPIO_OUTPUT_HIGH);
    gpio_pin_set_dt(&caps_pin, 1);

    k_msleep(1000);
    gpio_pin_set_dt(&caps_pin, 0);
    k_msleep(1000);

    // This will confirm the current image, which should ideally be done last in init
	dfu_init();
}

extern volatile int error;
extern volatile int uploaded;

int main(void)
{
    init();
	//    printk("Init done\n");
	// LOG_INF("USB DFU sample is initialized");
	//

    while (!uploaded) {
        for (int i = 0; i < error; i++)
        {
            gpio_pin_set_dt(&caps_pin, 1);
            k_msleep(200);
            gpio_pin_set_dt(&caps_pin, 0);
            k_msleep(200);
        }

        gpio_pin_set_dt(&caps_pin, 0);
        k_msleep(200);
        gpio_pin_set_dt(&caps_pin, 1);
        k_msleep(200);
        // gpio_pin_set_dt(&caps_pin, 0);
        // k_msleep(100);
        // gpio_pin_set_dt(&caps_pin, 1);
        // k_msleep(100);
        // gpio_pin_set_dt(&caps_pin, 0);
        // k_msleep(100);
    }

    while(true)
    {
        gpio_pin_set_dt(&caps_pin, 0);
        k_msleep(100);
        gpio_pin_set_dt(&caps_pin, 1);
        k_msleep(100);
    }

	return 0;
}

// extern "C" int main(void)
// {
// 	// printf("Hello World! %s\n", CONFIG_BOARD_TARGET);
//
//     //
//     // while (!gpio_is_ready_dt(&caps_pin) || !gpio_is_ready_dt(&ser_pin) || !gpio_is_ready_dt(&srclk_pin) || !gpio_is_ready_dt(&rclk_pin))
//     // {
//     //     k_busy_wait(1000000);
//     // }
//
//     // gpio_pin_set_dt(&caps_pin, 1);
//     // while(true)
//     // {
//     //
//     // }
//     // gpio_pin_configure_dt(&ser_pin, GPIO_OUTPUT_HIGH);
//     // gpio_pin_configure_dt(&srclk_pin, GPIO_OUTPUT_HIGH);
//     // gpio_pin_configure_dt(&rclk_pin, GPIO_OUTPUT_HIGH);
//     //
//     while (1) {
//         gpio_pin_set_dt(&caps_pin, 1);
//         k_msleep(500);
//         gpio_pin_set_dt(&caps_pin, 0);
//         k_msleep(500);
//         gpio_pin_set_dt(&caps_pin, 1);
//         k_msleep(500);
//         gpio_pin_set_dt(&caps_pin, 0);
//         k_msleep(500);
//     //     gpio_pin_set_dt(&ser_pin, 1);
//     //     gpio_pin_set_dt(&srclk_pin, 1);
//     //     gpio_pin_set_dt(&rclk_pin, 1);
//         // k_busy_wait(5000000);
//     //
//         gpio_pin_set_dt(&caps_pin, 1);
//     //     gpio_pin_set_dt(&ser_pin, 0);
//     //     gpio_pin_set_dt(&srclk_pin, 0);
//     //     gpio_pin_set_dt(&rclk_pin, 0);
//         k_msleep(1000);
//         printk("Hello World\n");
//         // k_busy_wait(5000000);
//     }
//
// 	return 0;
// }
