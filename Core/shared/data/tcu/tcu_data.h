#ifndef DATA_TCU_DATA_H_
#define DATA_TCU_DATA_H_

#include <stdint.h>
#include <stdbool.h>
#include "com_typ_common.h"
#include "tcu_data.h"
#include "tcu_app_state_manager.h"

/*============================================================================*/
/* Sensor Validity                                                            */
/*============================================================================*/

typedef enum
{
    TCU_SENSOR_VALID = 0,
    TCU_SENSOR_OUT_OF_RANGE,
} tcu_sensor_validity_t;

/*============================================================================*/
/* Sensor Data                                                                */
/*============================================================================*/

typedef struct
{
    float voltage_v;
    float percent;
    tcu_sensor_validity_t validity;
    uint32_t timestamp_ms;
} tcu_analog_sensor_t;

/*============================================================================*/
/* APPS Data (sensor readings only, written by acquisition service)           */
/*============================================================================*/

typedef struct
{
    tcu_analog_sensor_t sensor1;
    tcu_analog_sensor_t sensor2;
    float pedal_percent;
} tcu_apps_data_t;

/*============================================================================*/
/* BSE Data                                                                   */
/*============================================================================*/

typedef struct
{
    tcu_analog_sensor_t sensor;
    float pressure_psi;
    bool is_braking;
    bool is_hard_braking;
} tcu_bse_data_t;

/*============================================================================*/
/* Fault Data Structures                                                      */
/*============================================================================*/

typedef struct
{
    bool apps_implausibility;
    bool apps_sensor1_range;
    bool apps_sensor2_range;
    bool bse_range;
    bool apps_bse_plausibility;
} tcu_fault_status_t;

/*============================================================================*/
/* APPS Plausibility State (written by fault service)                         */
/*============================================================================*/

typedef struct
{
    bool is_plausible;
    bool implausibility_active;
    uint32_t implausibility_start_ms;
} tcu_apps_plausibility_t;

/*============================================================================*/
/* Motor Controller Data Structures                                           */
/*============================================================================*/

typedef struct
{
    int16_t rpm;
    float active_current_a;
    float reactive_current_a;
    float dc_voltage_v;
    float motor_temp_c;
    float inverter_temp_c;
    int16_t torque_actual;
    uint32_t last_update_ms;
} tcu_motor_data_t;

typedef struct
{
    float peak_ac_current_a;
    float continuous_ac_current_a;
    float torque_request_percent;
    bool enable;
    bool reverse;
    //TODO add speed request
} tcu_motor_request_t;

/*============================================================================*/
/* Initialization                                                             */
/*============================================================================*/

status_t tcu_data_init(void);

/*============================================================================*/
/* APPS Data Access                                                           */
/*============================================================================*/

status_t tcu_data_set_apps(const tcu_apps_data_t *apps_data);

status_t tcu_data_get_apps(tcu_apps_data_t *apps_data);

float tcu_data_get_apps_percent(void);

bool tcu_data_get_apps_fault(void);

/*============================================================================*/
/* APPS Plausibility Access                                                   */
/*============================================================================*/

void tcu_data_set_apps_plausibility(const tcu_apps_plausibility_t *plausibility);

void tcu_data_get_apps_plausibility(tcu_apps_plausibility_t *plausibility);

/*============================================================================*/
/* BSE Data Access                                                            */
/*============================================================================*/

status_t tcu_data_set_bse(const tcu_bse_data_t *bse_data);

status_t tcu_data_get_bse(tcu_bse_data_t *bse_data);

bool tcu_data_get_brake_active(void);

bool tcu_data_get_hard_braking(void);

/*============================================================================*/
/* Motor Data Access                                                          */
/*============================================================================*/

status_t tcu_data_set_motor(const tcu_motor_data_t *motor_data);

status_t tcu_data_get_motor(tcu_motor_data_t *motor_data);

float tcu_data_get_motor_rpm(void);

void tcu_data_set_motor_rpm(float rpm);

float tcu_data_get_motor_temp(void);

void tcu_data_set_motor_temp(float temp);

float tcu_data_get_inverter_temp(void);

void tcu_data_set_inverter_temp(float temp);

/*============================================================================*/
/* Motor Request Data Access                                                  */
/*============================================================================*/

status_t tcu_data_set_motor_request(const tcu_motor_request_t *motor_request_data);

status_t tcu_data_get_motor_request(tcu_motor_request_t *motor_request_data);

bool tcu_data_get_motor_request_enabled(void);

bool tcu_data_get_motor_request_reverse(void);

/*============================================================================*/
/* RTD Status Access                                                          */
/*============================================================================*/

void tcu_data_set_rtd_pressed(bool rtd_pressed);

bool tcu_data_get_rtd_pressed(void);

/*============================================================================*/
/* Fault Status Access                                                        */
/*============================================================================*/

status_t tcu_data_set_fault_status(const tcu_fault_status_t *fault_status);

status_t tcu_data_get_fault_status(tcu_fault_status_t *fault_status);

bool tcu_data_get_fault_active(void);

bool tcu_data_is_motor_enabled(void);

/*============================================================================*/
/* State Data Access                                                          */
/*============================================================================*/

void tcu_data_set_state(tcu_app_state_t tcu_state);

tcu_app_state_t tcu_data_get_state();

#endif /* DATA_TCU_DATA_H_ */
