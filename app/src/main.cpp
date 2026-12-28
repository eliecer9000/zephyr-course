#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "our_driver.h"

#define SLEEP_TIME_MS (CONFIG_APP_HEARTBEAT_PERIOD_MS)

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(our_driver0));

namespace {
    void test_sensor() {
        LOG_INF("Test function called.");
        
        struct sensor_value val;
        int ret = sensor_sample_fetch(dev);
        k_msleep(SLEEP_TIME_MS);
        ret = sensor_channel_get(dev, SENSOR_CHAN_ALL, &val);
        k_msleep(SLEEP_TIME_MS);

        return;
    }
}

int main(void)
{
    test_sensor();
    our_driver_custom_increase_count(dev);
    LOG_INF("Test done.");

    return 0;
}
