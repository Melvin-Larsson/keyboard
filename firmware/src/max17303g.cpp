
#include <zephyr/devicetree.h>
#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/drivers/i2c.h>
#include <string.h>
#include <stdio.h>

static const struct i2c_dt_spec i2c_spec = I2C_DT_SPEC_GET(DT_NODELABEL(fuel_gauge));

struct VoltageProtectionReg1
{
    float under_voltage_thershold;
    bool disable_under_voltage_protection;
    float open_circuit_voltage_threshold;
    float under_voltage_shutdown_threshold;
};

uint16_t read_register8(uint8_t addr)
{
    uint16_t result = 0;
    int status = i2c_write_read_dt(&i2c_spec, &addr, sizeof(addr), &result, sizeof(result));

    if (status < 0)
    {
        printk("Failed to read %x\n", addr);
        return 0;
    }

    return result;
}

uint16_t read_register16(uint16_t addr)
{
    uint16_t result = 0;
    int status = i2c_write_read_dt(&i2c_spec, &addr, sizeof(addr), &result, sizeof(result));

    if (status < 0)
    {
        printk("Failed to read %x\n", addr);
        return 0;
    }

    return result;
}

void write_register16(uint16_t addr, uint16_t data)
{
    uint16_t result = 0;
    int status = i2c_write_dt(&i2c_spec, (uint8_t*)&data, sizeof(data));

    if (status < 0)
    {
        printk("Failed to write %x\n", addr);
    }
}


namespace max17303g
{

static bool initialized = false;

int init()
{
    if (!i2c_is_ready_dt(&i2c_spec))
    {
        return 1;
    }

    // write_register16(0x1dd, 0);;

    initialized = true;

    return 0;
}

const char* str(float value)
{
    static char buffer[64];
    snprintf(buffer, sizeof(buffer), "%s%d.%d", value < 0 ? "-" : "", (int)value, (int)((value - (int)value) * 100));
    return buffer;
}

void overcurrent()
{
    uint16_t nodscth = read_register16(0x1dd);
    float scth = (-155 + ((nodscth >> 5) & 0b11111) * 5.0) / 10;
    float odth = (-77.5 + (nodscth & 0b11111) * 2.5) / 10;
    float octh = (38.75 - ((nodscth >> 10) & 0b11111) * 1.25) / 10;


    printk("nODSCTH: %x\n", nodscth);
    k_msleep(1);
    printk("Short circuit threshold: %s A\n", str(scth));
    k_msleep(1);
    printk("Overdischage threshold: %s A\n", str(odth));
    k_msleep(1);
    printk("Ocercharge %s A\n", str(octh));
    k_msleep(1);
}

void read_stuff()
{
    uint16_t nBattStatus = read_register16(0x1A8);
    uint16_t protStatus = read_register16(0x0D9);
    uint16_t hConfig2 = read_register16(0x0F5);;

    uint16_t min_max = read_register16(0x08);;
    float min_voltage = (min_max & 0xFF) * 20.0 / 1000.0;
    float max_voltage = ((min_max >> 8) & 0xFF) * 20.0 / 1000.0;

    // float max_voltage = read_register16(0x01a) * 0.078125 / 1000;

    printk("NbattStatus: %x, protStatus: %x, hConfig2 %x\n", nBattStatus, protStatus, hConfig2);
    printk("Min: %s V\n", str(min_voltage));
    k_msleep(1);
    printk("Max: %s V\n", str(max_voltage));

}

static uint32_t read_prot_alert()
{
    uint16_t addr = 0x0AF;
    uint16_t result = 0;
    int status = i2c_write_read_dt(&i2c_spec, &addr, sizeof(addr), &result, sizeof(result));

    if (status < 0)
    {
        printk("Failed to read prot alert register\n");
        return 0;
    }

    return result;
}

static uint32_t read_status()
{
    uint8_t addr = 0x00;
    uint16_t result = 0;
    int status = i2c_write_read_dt(&i2c_spec, &addr, sizeof(addr), &result, sizeof(result));

    if (status < 0)
    {
        printk("Failed to read status register\n");
        return 0;
    }

    return result;
}

static VoltageProtectionReg1 read_voltage_protection_reg_1()
{
    uint16_t reg_addr = 0x1D0;
    uint8_t addr[2] = {reg_addr & 0xFF, reg_addr >> 8};
    uint16_t result = 0;
    int status = i2c_write_read_dt(&i2c_spec, &addr, sizeof(addr), &result, sizeof(result));

    if (status < 0)
    {
        printk("Failed to read voltage protection register 1, %d\n", status);
        return VoltageProtectionReg1{};
    }
    float under_voltage_threshold = static_cast<float>((result >> 10) & 0b111111) * 20/1000 + 2.2;
    bool disable_under_voltage_protection = static_cast<bool>((result >> 9) & 0b1);
    float open_circuit_voltage_threshold = static_cast<uint32_t>((result >> 4) & 0b11111) * 40 / 1000 + under_voltage_threshold;
    float under_voltage_shutdown_threshold = static_cast<uint32_t>((result >> 0) & 0111) * 40 / 1000 + under_voltage_threshold - 0.32;
    return VoltageProtectionReg1
    {
        .under_voltage_thershold = under_voltage_threshold,
        .disable_under_voltage_protection = disable_under_voltage_protection,
        .open_circuit_voltage_threshold = open_circuit_voltage_threshold,
        .under_voltage_shutdown_threshold = under_voltage_shutdown_threshold
    };
}


void update()
{
    read_stuff();
    overcurrent();

    // VoltageProtectionReg1 vpreg1 = read_voltage_protection_reg_1();
    // printk("UVP: %f, DisUVP: %d, EOCVP: %f, UVShdn: %f\n", vpreg1.under_voltage_thershold, (int)vpreg1.disable_under_voltage_protection, vpreg1.open_circuit_voltage_threshold, vpreg1.under_voltage_shutdown_threshold);

    int status_reg = read_status();
    int prot_alert = read_prot_alert();
    printk("Status %x, prot alert %x\n", status_reg, prot_alert);

    // int status = i2c_write_dt(&i2c_spec, NULL, 0);
    // printk("Status %d\n", status);

    uint8_t reg_addr = 0x21;

    uint16_t result = 0;
    int status = i2c_write_read_dt(&i2c_spec, &reg_addr, sizeof(reg_addr), &result, sizeof(result));

    if (status >= 0)
    {
        printk("Result: %x\n", result);
    }
    // printk("Status: %d, Result: %d, %s\n", status, result, initialized ? "Init" : "Not init");
    // if (status < 0)
    // {
    //     printk("Error: %s\n", strerror(-status));
    // }


    // k_msleep(500);

}

SYS_INIT(init, APPLICATION, 999);

} // namespace max17303g

