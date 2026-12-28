
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "our_driver.h"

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

    if (NULL == dev)
    {
        LOG_INF("Device is NULL.\r\n");
        return -ENODEV;
    }

    if (NULL == dev->data)
    {
        LOG_INF("Device data is NULL.\r\n");
        return -ENODEV;
    }

    ((struct our_driver_data *)dev->data)->_count = 0;

    LOG_INF("Device initialized.\r\n");
    return 0;
}

static int our_driver_custom_increase_count_impl(const struct device *dev)
{
    if (NULL == dev)
    {
        return -ENODEV;
    }
    if (NULL == dev->data)
    {
        return -ENODEV;
    }
    if (((struct our_driver_data *)dev->data)->_count == INT32_MAX) {
        return -ERANGE;
    }

    ((struct our_driver_data *)dev->data)->_count++;
    LOG_INF("Custom increase count successfully called. New count: %d", ((struct our_driver_data *)dev->data)->_count);

    return 0;
}

static int our_driver_custom_set_count_impl(const struct device *dev, int32_t count)
{
    if (NULL == dev)
    {
        return -ENODEV;
    }
    if (NULL == dev->data)
    {
        return -ENODEV;
    }

    struct our_driver_data *data = dev->data;

    data->_count = count;
    LOG_INF("Custom set count successfully called. New count: %d", data->_count);

    return 0;
}

static const struct our_driver_api our_driver_api = {
    .sensor = {
        .sample_fetch = our_driver_sample_fetch,
        .channel_get = our_driver_channel_get,
    },
    .custom_increase_count = our_driver_custom_increase_count_impl,
    .custom_set_count = our_driver_custom_set_count_impl,
};


#define OUR_DRIVER_DEFINE(inst) \
    static struct our_driver_data data_##inst; \
    DEVICE_DT_INST_DEFINE(inst,\
        our_driver_init, NULL, \
        &data_##inst, NULL, \
        POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, \
        &our_driver_api)

DT_INST_FOREACH_STATUS_OKAY(OUR_DRIVER_DEFINE)
