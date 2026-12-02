#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#define DT_DRV_COMPAT our_driver

LOG_MODULE_REGISTER(our_driver, LOG_LEVEL_INF);

/* The devicetree node identifier for the "led0" alias. */
#define LED_NODE DT_ALIAS(driver_led)

// Initialize the LED GPIO specification
static const struct gpio_dt_spec our_driver_led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

static int our_driver_sample_fetch(const struct device *dev,
                  enum sensor_channel chan)
{
    (void)dev;

    LOG_INF("Sample fetch called");
    if (gpio_is_ready_dt(&our_driver_led))
    {
        gpio_pin_set_dt(&our_driver_led, 1);
    }

    return 0;
}

static int our_driver_channel_get(const struct device *dev,
				  enum sensor_channel chan,
				  struct sensor_value *val)
{
    (void)dev;
    (void)val;

    LOG_INF("Channel get called for channel: %d", chan);
    if (gpio_is_ready_dt(&our_driver_led))
    {
        gpio_pin_set_dt(&our_driver_led, 0);
    }

    return 0;
}

static int our_driver_init(const struct device *dev)
{
    if (!gpio_is_ready_dt(&our_driver_led))
    {
        LOG_INF("Device LED not ready.\r\n");
        return 0;    
    }

    if (gpio_pin_configure_dt(&our_driver_led, GPIO_OUTPUT_ACTIVE) < 0)
    {
        LOG_INF("Failed to configure LED pin.\r\n");
        return 0;
    }

    LOG_INF("Device initialized.\r\n");
    return 0;
}

static DEVICE_API(sensor, our_driver_api)= {
    .sample_fetch = our_driver_sample_fetch, 
    .channel_get = our_driver_channel_get,
};

#define DEV_INST(inst) DEVICE_DT_INST_DEFINE(inst, our_driver_init, NULL, NULL, NULL, POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, &our_driver_api);
DT_INST_FOREACH_STATUS_OKAY(DEV_INST)