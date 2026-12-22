#include <stdio.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/devicetree.h>
#include "sn74hc595.hpp"
#include "max17303g.hpp"
#include "dfu.h"

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static const struct gpio_dt_spec caps_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, caps), gpios);

static const struct gpio_dt_spec row1_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, row1), gpios);
static const struct gpio_dt_spec row2_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, row2), gpios);
static const struct gpio_dt_spec row3_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, row3), gpios);
static const struct gpio_dt_spec row4_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, row4), gpios);
static const struct gpio_dt_spec row5_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, row5), gpios);

bool ready = false;
int configured = 0;

void init()
{
    gpio_is_ready_dt(&caps_pin);
    gpio_pin_configure_dt(&caps_pin, GPIO_OUTPUT_HIGH);

    gpio_is_ready_dt(&row1_pin);
    gpio_pin_configure_dt(&row1_pin, GPIO_INPUT);

    gpio_is_ready_dt(&row2_pin);
    gpio_pin_configure_dt(&row2_pin, GPIO_INPUT);

    gpio_is_ready_dt(&row3_pin);
    gpio_pin_configure_dt(&row3_pin, GPIO_INPUT);

    gpio_is_ready_dt(&row4_pin);
    gpio_pin_configure_dt(&row4_pin, GPIO_INPUT);

    ready = gpio_is_ready_dt(&row5_pin);
    configured = gpio_pin_configure_dt(&row5_pin, GPIO_INPUT);

    // gpio_pin_set_dt(&row5_pin, 1);

    gpio_pin_set_dt(&caps_pin, 1);

    // This will confirm the current image, which should ideally be done last in init
	dfu_init();
}

extern volatile int error;
extern volatile int uploaded;

int main(void)
{
    init();

    constexpr uint32_t BASE = 0x50000000;
    volatile uint32_t* cnf9 = (volatile uint32_t *)(BASE + 0x724);

    // *cnf9 |= 0b11000;


    // while(true)
    // {
    //     printk("CNF[9] 0x%x\n", *cnf9);
    //     k_msleep(1000);
    // }

    // while(true)
    // {
    //     max17303g::update();
    //     gpio_pin_set_dt(&caps_pin, 0);
    //     k_msleep(200);
    //     gpio_pin_set_dt(&caps_pin, 1);
    //     k_msleep(200);
    // }

    // uint32_t BASE = 0x50000000;
    // volatile uint32_t* PIN9 = (volatile uint32_t*)(BASE + 0x724);
    // volatile uint32_t* OUT = (volatile uint32_t*)(BASE + 0x504);
    // while(true)
    // {
    //     // printk("here\n");
    //     printk("Config: %x, out: %x\n", *PIN9, *OUT);
    //     k_msleep(1000);
    // }
	//    printk("Init done\n");
	// LOG_INF("USB DFU sample is initialized");

    sn74hc595::set_all(true);
    while(true)
    {
        int row1_value = gpio_pin_get_dt(&row1_pin);
        int row2_value = gpio_pin_get_dt(&row2_pin);
        int row3_value = gpio_pin_get_dt(&row3_pin);
        int row4_value = gpio_pin_get_dt(&row4_pin);
        int row5_value = gpio_pin_get_dt(&row5_pin);

        // printk("%d\n", row5_value);
        bool any = row1_value || row2_value || row3_value || row4_value || row5_value;
        gpio_pin_set_dt(&caps_pin, any);
        printk("%d%d%d%d%d\n", row1_value, row2_value, row3_value, row4_value, row5_value);
        printk("CNF[9] 0x%x\n", *cnf9);

        k_msleep(100);
    }

    while (!uploaded) {
        for (int i = 0; i < error; i++)
        {
            gpio_pin_set_dt(&caps_pin, 1);
            k_msleep(200);
            gpio_pin_set_dt(&caps_pin, 0);
            k_msleep(200);
        }

        gpio_pin_set_dt(&caps_pin, 0);
        sn74hc595::set_all(false);
        k_msleep(5000);
        sn74hc595::set_all(true);
        gpio_pin_set_dt(&caps_pin, 1);
        k_msleep(5000);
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
