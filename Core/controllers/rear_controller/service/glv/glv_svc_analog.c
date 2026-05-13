#include "glv_svc_analog.h"

#include "glv_svc_thermistor.h"
#include "mcu_config.h"
#include "mcu_svc_analog.h"

static inline const mcu_analog_config_t* glv_get_config(mcu_analog_channel_id_t channel_id)
{
    return mcu_svc_get_channel_config(channel_id);
}

static inline void glv_read_sensor(mcu_analog_channel_id_t channel_id, float *voltage)
{
    mcu_svc_get_analog_voltage(channel_id, voltage);
}

float glv_svc_analog_update(mcu_analog_channel_id_t glv_channel_id)
{
    const mcu_analog_config_t *glv_config = glv_get_config(glv_channel_id);

    if (glv_config != NULL)
    {
        float voltage = 0.0f;
        glv_read_sensor(glv_channel_id, &voltage);

        if (glv_channel_id == BATT_HIGHEST_TEMP)
        {
            return glv_svc_convert_voltage_to_temperature(voltage);
        }

        return voltage;
    }

    return 0.0f;
}
