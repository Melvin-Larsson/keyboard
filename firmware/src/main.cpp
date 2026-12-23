#include <stdio.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/devicetree.h>
#include <zephyr/input/input.h>
#include <zephyr/usb/usbd.h>
#include <zephyr/usb/class/usbd_hid.h>
#include "max17303g.hpp"
#include "dfu.h"

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static const struct gpio_dt_spec caps_pin = GPIO_DT_SPEC_GET(DT_PATH(leds, caps), gpios);
static const struct device* hid_device = DEVICE_DT_GET_ONE(zephyr_hid_device);

static const uint8_t hid_report_desc[] = HID_KEYBOARD_REPORT_DESC(HID_KEY_MENU);

constexpr size_t REPORT_COUNT = 6;
UDC_STATIC_BUF_DEFINE(report, REPORT_COUNT);

volatile bool event_occured = false;
volatile bool presses[256];
constexpr size_t MAX_KEY_CODE = sizeof(presses) / sizeof(bool) - 1;

void on_input(struct input_event* event, void *user_data)
{
    if (event->type != INPUT_EV_KEY)
    {
        return;
    }

    if (event->code == 330)
    {
        return;
    }

    if (event->code > MAX_KEY_CODE)
    {
        printk("Key code %d is too high, igoring\n", event->code);
        return;
    }

    if (presses[event->code] != event->value)
    {
        event_occured = true;
        presses[event->code] = event->value;
        printk("Input event %d (%d)\n", event->code, event->type);
    }
}

INPUT_CALLBACK_DEFINE(NULL, on_input, NULL);

static void iface_ready(const struct device* dev, const bool ready)
{
    printk("Inteface ready: %s\n", ready ? "true" : "false");
}

static int get_report(const struct device* dev, const uint8_t type, const uint8_t id, const uint16_t length, uint8_t* const buf)
{
    printk("Get report, type %d, id: %d, len %d\n", type, id, length);

    return 0;
};

static int set_report(const struct device* dev, const uint8_t type, const uint8_t id, const uint16_t len, const uint8_t *const buf)
{
    printk("Set report, type %d, id: %d, len %d\n", type, id, len);

    return 0;
}

static void set_idle(const struct device* dev, const uint8_t id, const uint32_t duration)
{
    printk("Set idle, id %d, duration: %d\n", id, duration);
}

static uint32_t get_idle(const struct device* dev, const uint8_t id)
{
    printk("Get idle for id %d\n", id);
    return 0;
}

static void set_protocol(const struct device* dev, const uint8_t protocol)
{
    printk("Protocol set to '%s'\n", protocol == 0 ? "Boot" : "Report");
}

static void output_report(const struct device* dev, const uint16_t length, const uint8_t* buf)
{
    printk("Set output report, length: %d\n", length);
}

struct hid_device_ops ops = {
	.iface_ready = iface_ready,
	.get_report = get_report,
	// .verify_set_report = kb_verify_set_report,
	.set_report = set_report,
	.set_idle = set_idle,
	.get_idle = get_idle,
	.set_protocol = set_protocol,
	.output_report = output_report,
};

void init()
{
    gpio_is_ready_dt(&caps_pin);
    gpio_pin_configure_dt(&caps_pin, GPIO_OUTPUT_HIGH);

    gpio_pin_set_dt(&caps_pin, 1);

    if (!device_is_ready(hid_device))
    {
        printk("HID device not ready\n");
        return;
    }

    int ret = hid_device_register(hid_device, hid_report_desc, sizeof(hid_report_desc), &ops);
    if (ret != 0)
    {
        printk("Failed to register hid device: %d\n", ret);
        return;
    }

    ret = hid_device_set_in_polling(hid_device, 1000);
    if (ret) {
        printk("Failed to set IN report polling period, %d\n", ret);
    }

    ret = hid_device_set_out_polling(hid_device, 1000);
    if (ret != 0 && ret != -ENOTSUP) {
        printk("Failed to set OUT report polling period, %d\n", ret);
    }

    // This will confirm the current image, which should ideally be done last in init
	dfu_init();
}

int main(void)
{
    init();

    while (true)
    {
        for (size_t i = 0; i < sizeof(report); i++)
        {
            report[i] = 0;
        }

        size_t report_index = 2;
        for (size_t i = 0; i <= MAX_KEY_CODE; i++)
        {
            if (presses[i])
            {
                report[report_index++] = i;

                if (report_index > 7)
                {
                    break;
                }
            }
        }

        if (event_occured)
        {
            int ret = hid_device_submit_report(hid_device, REPORT_COUNT, report);
        }

        k_msleep(100);
    }
	return 0;
}
