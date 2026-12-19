#define _DEFAULT_SOURCE

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

#include <wiringx.h>

#include "driver_sht30.h"

#define I2C_DEV "/dev/i2c-1"
#define READ_PERIOD_MS 2000U

/* SHT30_ADDRESS_1 is the 8-bit form used by the driver (0x45 << 1). */
#define SHT30_I2C_ADDRESS (SHT30_ADDRESS_1 >> 1)

static int i2c_fd = -1;

static uint8_t app_i2c_init(void)
{
    i2c_fd = wiringXI2CSetup(I2C_DEV, SHT30_I2C_ADDRESS);
    if (i2c_fd < 0)
    {
        return 1;
    }

    return 0;
}

static uint8_t app_i2c_deinit(void)
{
    if (i2c_fd < 0)
    {
        return 1;
    }

    if (close(i2c_fd) < 0)
    {
        return 1;
    }

    i2c_fd = -1;
    return 0;
}

static uint8_t app_i2c_write_address16(uint8_t addr, uint16_t command,
                                       uint8_t *data, uint16_t length)
{
    uint8_t buffer[2 + length];
    ssize_t written;

    if (i2c_fd < 0 || (addr >> 1) != SHT30_I2C_ADDRESS)
    {
        return 1;
    }

    buffer[0] = (uint8_t)(command >> 8);
    buffer[1] = (uint8_t)command;

    for (uint16_t i = 0; i < length; i++)
    {
        buffer[2 + i] = data[i];
    }

    written = write(i2c_fd, buffer, sizeof(buffer));
    return (written == (ssize_t)sizeof(buffer)) ? 0 : 1;
}

static uint8_t app_i2c_read_address16(uint8_t addr, uint16_t command,
                                      uint8_t *data, uint16_t length)
{
    uint8_t command_buffer[2];
    ssize_t written;
    ssize_t read_count;

    if (i2c_fd < 0 || (addr >> 1) != SHT30_I2C_ADDRESS)
    {
        return 1;
    }

    command_buffer[0] = (uint8_t)(command >> 8);
    command_buffer[1] = (uint8_t)command;

    written = write(i2c_fd, command_buffer, sizeof(command_buffer));
    if (written != (ssize_t)sizeof(command_buffer))
    {
        return 1;
    }

    usleep(20000U);

    read_count = read(i2c_fd, data, length);
    return (read_count == (ssize_t)length) ? 0 : 1;
}

static void app_delay_ms(uint32_t milliseconds)
{
    usleep(milliseconds * 1000U);
}

static void app_debug_print(const char *const format, ...)
{
    va_list args;

    va_start(args, format);
    vprintf(format, args);
    va_end(args);
}

static void app_receive_callback(uint16_t type)
{
    (void)type;
}

int main(void)
{
    sht30_handle_t sensor;

    if (wiringXSetup("milkv_duo", NULL) == -1)
    {
        printf("Failed to initialize wiringX\n");
        wiringXGC();
        return 1;
    }

    DRIVER_SHT30_LINK_INIT(&sensor, sht30_handle_t);
    DRIVER_SHT30_LINK_IIC_INIT(&sensor, app_i2c_init);
    DRIVER_SHT30_LINK_IIC_DEINIT(&sensor, app_i2c_deinit);
    DRIVER_SHT30_LINK_IIC_WRITE_ADDRESS16(&sensor, app_i2c_write_address16);
    DRIVER_SHT30_LINK_IIC_READ_ADDRESS16(&sensor, app_i2c_read_address16);
    DRIVER_SHT30_LINK_DELAY_MS(&sensor, app_delay_ms);
    DRIVER_SHT30_LINK_DEBUG_PRINT(&sensor, app_debug_print);
    DRIVER_SHT30_LINK_RECEIVE_CALLBACK(&sensor, app_receive_callback);

    if (sht30_set_addr_pin(&sensor, SHT30_ADDRESS_1) != 0 ||
        sht30_init(&sensor) != 0 ||
        sht30_set_repeatability(&sensor, SHT30_REPEATABILITY_HIGH) != 0)
    {
        printf("Failed to initialize the SHT30 sensor at 0x%02X\n",
               SHT30_I2C_ADDRESS);
        if (i2c_fd >= 0)
        {
            (void)app_i2c_deinit();
        }
        wiringXGC();
        return 1;
    }

    printf("SHT30 initialized on %s at address 0x%02X\n",
           I2C_DEV, SHT30_I2C_ADDRESS);

    while (1)
    {
        uint16_t temperature_raw;
        uint16_t humidity_raw;
        float temperature;
        float humidity;

        if (sht30_single_read(&sensor, SHT30_BOOL_FALSE,
                              &temperature_raw, &temperature,
                              &humidity_raw, &humidity) == 0)
        {
            printf("Temperature: %.2f C | Humidity: %.2f %%\n",
                   temperature, humidity);
        }
        else
        {
            printf("Failed to read the SHT30 sensor\n");
        }

        app_delay_ms(READ_PERIOD_MS);
    }
}
