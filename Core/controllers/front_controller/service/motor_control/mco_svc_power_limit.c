#include <stdbool.h>
#include "mco_svc_bamocar.h"
#include "acu_data.h"
#include "tcu_data.h"
#include <math.h>


#include "mco_svc_power_limit.h"

///TODO move this to data layer and add getters and setters instead of local static
static float g_power_limit = 0.0f; //kW
static bool g_initialized = false;

void mco_svc_power_limit_init()
{
    g_power_limit = 80000;
    g_initialized = true;
}

/* 
look at pack voltage and decides what maximum DC current is, calculate what torque request corrosponds to this number
*/
float mco_svc_power_limit_calculate_max_torque_percent1()
{
    float rpm = tcu_data_get_motor_rpm();
    float mechanical_torque = g_power_limit * BAMOCAR_EFFICIENCY / (rpm * 2 * 3.14 / 60);
    float phase_current_rms = mechanical_torque / BAMOCAR_MOTOR_KT_CONSTANT;
    float phase_current_peak = phase_current_rms * 1.414 / BAMOCAR_PEAK_CURRENT;

    return phase_current_peak;
}


/* 
rpm / mechanical power based
*/
float mco_svc_power_limit_calculate_max_torque_percent2()
{
    float kp = 0.00001;
    float ki = 0.00001;

    float rpm = tcu_data_get_motor_rpm();
    float mechanical_torque = g_power_limit * BAMOCAR_EFFICIENCY / (fmaxf(1, rpm) * 2 * 3.14 / 60);
    float phase_current_rms = mechanical_torque / BAMOCAR_MOTOR_KT_CONSTANT;
    float phase_current_peak = phase_current_rms * 1.414 / BAMOCAR_PEAK_CURRENT;


    float dc_power = acu_data_get_aculv_battery_power();
    float error = g_power_limit - dc_power;


    static uint32_t old_sample_time = 0.0f;
    uint32_t current_time = HAL_GetTick();

    if (old_sample_time == 0)
    {
        old_sample_time = current_time;
        return phase_current_peak;
    }

    float dt = (float)(current_time - old_sample_time) / 1000.0f;
    static float integration = 0.0f;

    if (error < 0.0f) 
    {
        integration += (error * ki * dt);
    } 
    else 
    {
        integration = 0.0f; 
    }

    integration = clamp_float(integration, -0.3f, 0.0f);

    float correction = (kp * error) + integration;

    correction = fminf(correction, 0.0f);

    float corrected_phase_current_peak = phase_current_peak + correction;

    return clamp_float(corrected_phase_current_peak, 0.0f, 1.0f);

}
