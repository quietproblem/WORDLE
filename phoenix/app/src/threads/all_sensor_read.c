#include <zephyr/logging/log.h>
#include <zephyr/drivers/sensor.h>

#include <phoenix/threads/adxl375.h>
#include <phoenix/threads/bmi270.h>
#include <phoenix/threads/bmp390.h>
#include <phoenix/threads/gnss.h>

#include <phoenix/zbus.h>
#include <phoenix/event.h>

LOG_MODULE_REGISTER(all_sensors);

typedef struct sensor_bundle
{
    struct adxl375_zbus_msg adxl;
    struct bmi270_zbus_msg bmi;
    struct bmp390_zbus_msg bmp;
    struct gnss_zbus_msg gnss;
} sensor_bundle_t;

int
read_all_sensors(struct sensor_bundle *bundle)
{
    // first check if out is NULL bc we need to write to it
    if (bundle == NULL)
    {
        LOG_ERR("bundle is NULL");
        return -EINVAL;
    }

    bundle->adxl = (struct adxl375_zbus_msg){UNKNOWN_SENSOR_VALUE};
    bundle->bmi = (struct bmi270_zbus_msg){UNKNOWN_SENSOR_VALUE};
    bundle->bmp = (struct bmp390_zbus_msg){UNKNOWN_SENSOR_VALUE};
    bundle->gnss = (struct gnss_zbus_msg){UNKNOWN_SENSOR_VALUE};

    // read each sensor channel, if not updated yet, set to unknown or zero
    // zbus_chan_read returns 0 on success

    if (zbus_chan_read(&adxl375_zbus_chan, &bundle->adxl, K_NO_WAIT) != 0)
    {
        bundle->adxl.accel_x = UNKNOWN_SENSOR_VALUE;
        bundle->adxl.accel_y = UNKNOWN_SENSOR_VALUE;
        bundle->adxl.accel_z = UNKNOWN_SENSOR_VALUE;
    }

    if (zbus_chan_read(&bmi270_zbus_chan, &bundle->bmi, K_NO_WAIT) != 0)
    {
        bundle->bmi.accel_x = UNKNOWN_SENSOR_VALUE;
        bundle->bmi.accel_y = UNKNOWN_SENSOR_VALUE;
        bundle->bmi.accel_z = UNKNOWN_SENSOR_VALUE;

        bundle->bmi.gyro_x = UNKNOWN_SENSOR_VALUE;
        bundle->bmi.gyro_y = UNKNOWN_SENSOR_VALUE;
        bundle->bmi.gyro_z = UNKNOWN_SENSOR_VALUE;
    }

    if (zbus_chan_read(&bmp390_zbus_chan, &bundle->bmp, K_NO_WAIT) != 0)
    {
        bundle->bmp.ambient_temp = UNKNOWN_SENSOR_VALUE;
        bundle->bmp.pressure = UNKNOWN_SENSOR_VALUE;
    }

    if (zbus_chan_read(&gnss_zbus_chan, &bundle->gnss, K_NO_WAIT) != 0)
    {
        // zero GNSS data if channel hasn't updated yet
        bundle->gnss.data.utc.century_year = 0;
        bundle->gnss.data.utc.month = 0;
        bundle->gnss.data.utc.month_day = 0;
        bundle->gnss.data.utc.hour = 0;
        bundle->gnss.data.utc.minute = 0;
        bundle->gnss.data.utc.millisecond = 0;
        bundle->gnss.data.nav_data.latitude = 0;
        bundle->gnss.data.nav_data.longitude = 0;
        bundle->gnss.data.nav_data.altitude = 0;
        bundle->gnss.data.info.satellites_cnt = 0;
    }

    return 0;
}
