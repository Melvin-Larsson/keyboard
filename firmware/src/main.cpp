#include <stdio.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/devicetree.h>

static const struct gpio_dt_spec caps_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, caps), gpios);
static const struct gpio_dt_spec ser_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, ser), gpios);
static const struct gpio_dt_spec srclk_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, srclk), gpios);
static const struct gpio_dt_spec rclk_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, rclk), gpios);

// void init()
// {
//     while(true)
//     {
//         volatile uint32_t *reg1 = (volatile uint32_t*)(0x50000000 + 0x70C);
//         volatile uint32_t *reg2 = (volatile uint32_t*)(0x50000000 + 0x710);
//         volatile uint32_t *reg3 = (volatile uint32_t*)(0x50000000 + 0x714);
//         volatile uint32_t *reg4 = (volatile uint32_t*)(0x50000000 + 0x724);
//         *reg1 = 3;
//         *reg2 = 3;
//         *reg3 = 3;
//         *reg4 = 3;
//
//         volatile uint32_t *out1 = (volatile uint32_t*)(0x50000000 + 0x508);
//         // *out1 = 0;
//         *out1 = 0x38;
//
//         volatile uint32_t *out2 = (volatile uint32_t*)(0x50000300 + 0x508);
//         *out2 = 0x200;
//     }
// }
//
// void loop()
// {
//
// }

extern "C" int main(void)
{
	// printf("Hello World! %s\n", CONFIG_BOARD_TARGET);

    //
    // while (!gpio_is_ready_dt(&caps_pin) || !gpio_is_ready_dt(&ser_pin) || !gpio_is_ready_dt(&srclk_pin) || !gpio_is_ready_dt(&rclk_pin))
    // {
    //     k_busy_wait(1000000);
    // }

    gpio_is_ready_dt(&caps_pin);
    gpio_pin_configure_dt(&caps_pin, GPIO_OUTPUT_HIGH);
    // gpio_pin_set_dt(&caps_pin, 1);
    // while(true)
    // {
    //
    // }
    // gpio_pin_configure_dt(&ser_pin, GPIO_OUTPUT_HIGH);
    // gpio_pin_configure_dt(&srclk_pin, GPIO_OUTPUT_HIGH);
    // gpio_pin_configure_dt(&rclk_pin, GPIO_OUTPUT_HIGH);
    //
    while (1) {
        gpio_pin_set_dt(&caps_pin, 1);
    //     gpio_pin_set_dt(&ser_pin, 1);
    //     gpio_pin_set_dt(&srclk_pin, 1);
    //     gpio_pin_set_dt(&rclk_pin, 1);
        // k_busy_wait(5000000);
        k_msleep(1000);
    //
        gpio_pin_set_dt(&caps_pin, 0);
    //     gpio_pin_set_dt(&ser_pin, 0);
    //     gpio_pin_set_dt(&srclk_pin, 0);
    //     gpio_pin_set_dt(&rclk_pin, 0);
        k_msleep(1000);
        printk("Hello World\n");
        // k_busy_wait(5000000);
    }

	return 0;
}
