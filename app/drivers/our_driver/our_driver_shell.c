#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>

static const struct device *const sensor_dev = DEVICE_DT_GET(DT_NODELABEL(our_driver0));

static int cmd_fetch(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	if (!device_is_ready(sensor_dev)) {
		shell_error(sh, "%s is not ready", sensor_dev->name);
		return -ENODEV;
	}

	int ret = sensor_sample_fetch(sensor_dev);

	if (ret < 0) {
		shell_error(sh, "sensor_sample_fetch failed: %d", ret);
		return ret;
	}

	return 0;
}

static int cmd_read(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	if (!device_is_ready(sensor_dev)) {
		shell_error(sh, "%s is not ready", sensor_dev->name);
		return -ENODEV;
	}

	struct sensor_value val = {0};
	int ret = sensor_channel_get(sensor_dev, SENSOR_CHAN_ALL, &val);

	if (ret < 0) {
		shell_error(sh, "sensor_channel_get failed: %d", ret);
		return ret;
	}

	shell_print(sh, "Sensor value: %d.%06d", val.val1, val.val2);

	return 0;
}

static int cmd_info(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	shell_print(sh, "Name: %s", sensor_dev->name);
	shell_print(sh, "Device is Ready: %s", device_is_ready(sensor_dev) ? "yes" : "no");
	return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sensor_root_cmds,
	SHELL_CMD(fetch, NULL, "Fetch a sensor sample", cmd_fetch),
	SHELL_CMD(read, NULL, "Read the sensor channel", cmd_read),
	SHELL_CMD(info, NULL, "Show device name and ready state", cmd_info),
	SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensor, &sensor_root_cmds, "Sensor commands", NULL);
