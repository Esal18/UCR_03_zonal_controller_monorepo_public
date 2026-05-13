#include "task_fast.h"
#include "cmsis_os2.h"

#include "tcu_data.h"
#include "mcu_svc_analog.h"
#include "tcu_svc_pedals.h"
#include "tcu_svc_fault.h"
#include "fco_svc_rtd.h"
#include "tcu_svc_can_route.h"
#include "tcu_svc_logging.h"
#include "fco_svc_dash_lights.h"

#include "acu_svc_can_route.h"

#include "pdm_svc_channel.h"
#include "pdm_config.h"

#include "acu_data.h"

#include "rco_data.h"
#include "rco_svc_can_route.h"

#include "mco_svc_bamocar.h"

static const uint32_t period = 100;
static uint32_t nextWakeTime;

void task_fast_init(void)
{
	nextWakeTime = osKernelGetTickCount();

//	while(1)
//	{
//		HAL_GPIO_WritePin(GPIOF, GPIO_PIN_11, GPIO_PIN_SET);
//		osDelay(500);
//		HAL_GPIO_WritePin(GPIOF, GPIO_PIN_11, GPIO_PIN_RESET);
//		osDelay(500);
//	}

	//---------------- PDM ----------------//
	//CRITICAL
	pdm_svc_channel_init(SDC_START);
	pdm_svc_channel_enable(SDC_START, true);
	pdm_svc_channel_set_duty(SDC_START, 100);

	// energ meter power
	pdm_svc_channel_init(VBATT_SW_2);
	pdm_svc_channel_enable(VBATT_SW_2, true);
	pdm_svc_channel_set_duty(VBATT_SW_2, 100);

	pdm_svc_channel_init(IMD_LIGHT);
	pdm_svc_channel_enable(IMD_LIGHT, false);

	pdm_svc_channel_init(BMS_LIGHT);
	pdm_svc_channel_enable(BMS_LIGHT, false);

	pdm_svc_channel_init(RTD_LIGHT);
	pdm_svc_channel_enable(RTD_LIGHT, false);
//
//
//	//NOT CRITICAL
//	pdm_svc_channel_init(STEERING_WHEEL);
//	pdm_svc_channel_enable(STEERING_WHEEL, true);
//
//	pdm_svc_channel_init(KVASER);
//	pdm_svc_channel_enable(KVASER, true);

	//---------------- TCU ----------------//
//	tcu_data_init();

	tcu_svc_can_route_init();

	mcu_svc_analog_init();
	mcu_svc_analog_start(APPS1);
	mcu_svc_analog_start(APPS2);
	mcu_svc_analog_start(BSE1);
	fco_svc_dash_lights_init();

	//---------------- ACCUMULATOR ----------------//
	acu_svc_can_route_init();
	acu_data_init();

	//---------------- BAMOCAR ----------------//
	mco_svc_bamocar_init();
	mco_svc_bamocar_request_data(BAMOCAR_REG_RPM_ACTUAL, BAMOCAR_REPEAT_10MS);
	mco_svc_bamocar_request_data(BAMOCAR_REG_MOTOR_TEMP, BAMOCAR_REPEAT_100MS);
	mco_svc_bamocar_request_data(BAMOCAR_REG_INVERTER_TEMP, BAMOCAR_REPEAT_100MS);
	
	//---------------- RCO ----------------//
	rco_svc_can_route_init();
	
}

void task_fast_loop(void)
{
	nextWakeTime += period;


	//---------------- PDM ----------------//
	//only for updating vnf watchdog for now
	//TODO is there a better way to do this?
	pdm_svc_channel_update(SDC_START);
	pdm_svc_channel_update(IMD_LIGHT);
	pdm_svc_channel_update(BMS_LIGHT);
	pdm_svc_channel_update(RTD_LIGHT);


	//---------------- TCU ----------------//
	tcu_svc_apps_update(APPS1, APPS2);
	tcu_svc_bse_update(BSE1);

	fco_svc_rtd_button_update();

	tcu_svc_can_tx_bse_data();
	tcu_svc_can_tx_apps_data();
	tcu_svc_can_tx_motor_data();

	fco_svc_dash_lights_update();

	//---------------- ACCUMULATOR ----------------//
	//acu_svc_set_acu_fault_timeout();

	osDelayUntil(nextWakeTime);
}
