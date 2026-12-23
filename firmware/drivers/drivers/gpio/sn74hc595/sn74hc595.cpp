#define DT_DRV_COMPAT ti_sn74hc595

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/gpio/gpio_utils.h>

namespace sn74hc595
{

struct config
{
    struct gpio_driver_config config;
    gpio_dt_spec ser_pin;
    gpio_dt_spec srclk_pin;
    gpio_dt_spec rclk_pin;
    uint32_t pin_count;
};

struct data
{
    struct gpio_driver_data data;
    uint32_t output;
};

constexpr uint32_t TOGGLE_DELAY_US = 10;

static void toggle(const struct gpio_dt_spec& pin)
{
    gpio_pin_set_dt(&pin, true);
    k_busy_wait(TOGGLE_DELAY_US);
    gpio_pin_set_dt(&pin, false);
    k_busy_wait(TOGGLE_DELAY_US);
}

int set_output(const struct device* dev, uint32_t output)
{
    auto* config = reinterpret_cast<const struct config*>(dev->config);
    auto* data = reinterpret_cast<struct data*>(dev->data);
    for (uint32_t i = 0; i < config->pin_count; i++)
    {
        bool value = (output >> (config->pin_count - i - 1)) & 1;
        gpio_pin_set_dt(&config->ser_pin, value);
        k_busy_wait(TOGGLE_DELAY_US);
        toggle(config->srclk_pin);
    }

    k_busy_wait(TOGGLE_DELAY_US);
    toggle(config->rclk_pin);
    data->output = output;

    // printk("Output %x\n", data->output);

    return 0;
}


int init(const struct device* dev)
{
    auto* config = reinterpret_cast<const struct config*>(dev->config);
    auto* data = reinterpret_cast<struct data*>(dev->data);
    if (!gpio_is_ready_dt(&config->ser_pin) || !gpio_is_ready_dt(&config->srclk_pin) || !gpio_is_ready_dt(&config->rclk_pin))
    {
        // printk("GPIO pins not ready\n");
        return 1;
    }

    if (gpio_pin_configure_dt(&config->ser_pin, GPIO_OUTPUT_LOW) != 0 || gpio_pin_configure_dt(&config->srclk_pin, GPIO_OUTPUT_LOW) != 0 || gpio_pin_configure_dt(&config->rclk_pin, GPIO_OUTPUT_LOW) != 0)
    {
        // printk("Failed to init GPIO pins");
        return 1;
    }

    set_output(dev, 0);

    return 0;
}

int port_get_raw(const struct device *dev, gpio_port_value_t *value)
{
    auto* data = reinterpret_cast<struct data*>(dev->data);
    *value = data->output;
    printk("Get raw %x\n", *value);
    return 0;
}

int port_set_bits_raw(const struct device *dev, gpio_port_pins_t mask)
{
    printk("Set %x\n", mask);
    auto* data = reinterpret_cast<struct data*>(dev->data);
    uint32_t output = data->output | mask;
    return set_output(dev, output);
}

int port_clear_bits_raw(const struct device *dev, gpio_port_pins_t mask)
{
    printk("Clear %x\n", mask);
    auto* data = reinterpret_cast<struct data*>(dev->data);
    uint32_t output = data->output & ~mask;
    return set_output(dev, output);
}

int port_set_masked_raw(const struct device *dev, gpio_port_pins_t mask, gpio_port_value_t value)
{
    auto* data = reinterpret_cast<struct data*>(dev->data);
    uint32_t output = data->output & ~mask;
    output |= (mask & value);
    // printk("Masked %x (%x %x)\n", output, mask, value);
    // k_busy_wait(100);
    // if (output == 7)
    // {
    //     k_busy_wait(10000000);
    // }

    return set_output(dev, output);
}


int port_toggle_bits_raw(const struct device *dev, gpio_port_pins_t mask)
{
    printk("Toggle\n");
    auto* data = reinterpret_cast<struct data*>(dev->data);
    uint32_t output = data->output ^ mask;
    return set_output(dev, output);
}

int pin_configure(const struct device *dev, gpio_pin_t pin, gpio_flags_t flags)
{
    // k_msleep(1);
    printk("Configure %x\n", flags);
    // k_msleep(1);
    // if (flags & GPIO_OUTPUT_ACTIVE || flags & GPIO_OUTPUT_HIGH)
    // {
    // // k_msleep(1);
    // //     printk("Set pin %d\n", pin);
    // // k_msleep(1);
    //     port_set_bits_raw(dev, 1 << pin);
    // }
    //
    // if (flags & GPIO_OUTPUT_INACTIVE || flags & GPIO_OUTPUT_LOW)
    // {
    // // k_msleep(1);
    // //     printk("Clear pin %d\n", pin);
    // // k_msleep(1);
    //     port_clear_bits_raw(dev, 1 << pin);
    // }
    return 0;
}


static DEVICE_API(gpio, api) = 
{
    .pin_configure = sn74hc595::pin_configure,
    .port_get_raw = sn74hc595::port_get_raw,
    .port_set_masked_raw = sn74hc595::port_set_masked_raw,
    .port_set_bits_raw = sn74hc595::port_set_bits_raw,
    .port_clear_bits_raw = sn74hc595::port_clear_bits_raw,
    .port_toggle_bits = sn74hc595::port_toggle_bits_raw
};

} // namespace sn74hc595

#define SN74HC595_INIT(n)                                                   \
    static const struct sn74hc595::config config_##n                        \
    {                                                                       \
        .config = GPIO_COMMON_CONFIG_FROM_DT_INST(n),                       \
        .ser_pin = GPIO_DT_SPEC_INST_GET(n, ser_gpios),                     \
        .srclk_pin = GPIO_DT_SPEC_INST_GET(n, srclk_gpios),                 \
        .rclk_pin = GPIO_DT_SPEC_INST_GET(n, rclk_gpios),                   \
        .pin_count = DT_INST_PROP(n, ngpios)                                \
    };                                                                      \
    static struct sn74hc595::data data_##n                                  \
    {                                                                       \
        .output = 0                                                         \
    };                                                                      \
    DEVICE_DT_INST_DEFINE(n, sn74hc595::init, nullptr, &data_##n,           \
            &config_##n, POST_KERNEL, 20, &sn74hc595::api);                \

DT_INST_FOREACH_STATUS_OKAY(SN74HC595_INIT)
