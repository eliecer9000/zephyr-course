#ifndef OUR_DRIVER_H_
#define OUR_DRIVER_H_

#include <errno.h>
#include <stdbool.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>

struct our_driver_data {
    int32_t _count;
};

/* The sensor API must stay the first member so the standard sensor_* calls still work. */
struct our_driver_api {
	struct sensor_driver_api sensor;
	int (*custom_increase_count)(const struct device *dev);
};

static inline int our_driver_custom_increase_count(const struct device *dev)
{
	const struct our_driver_api *api = (const struct our_driver_api *)dev->api;

	if (api->custom_increase_count == NULL) {
		return -ENOSYS;
	}

	return api->custom_increase_count(dev);
}

#endif /* OUR_DRIVER_H_ */
