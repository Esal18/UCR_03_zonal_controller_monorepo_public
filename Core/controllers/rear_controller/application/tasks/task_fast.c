#include "task_fast.h"
#include "cmsis_os2.h"

#include "tcu_data.h"
#include "tcu_svc_can_route.h"
#include "mcu_config.h"
#include "mcu_svc_analog.h"
#include "glv_svc_analog.h"

#include "pdm_svc_channel.h"
#include "pdm_config.h"

#include "acu_svc_can_route.h"

#include "rco_data.h"
#include "rco_svc_logging.h"

#include "rco_svc_brake_light.h"
#include "rco_svc_buzzer.h"
#include "rco_svc_tssi.h"
#include "rco_svc_reset_button.h"

#include "rco_svc_bamocar.h"

#include "acu_data.h"

#include "mcu_svc_hsd.h"
#include "mcu_config.h"


static const uint32_t period = 10;
static uint32_t nextWakeTime;

void task_fast_init(void)
{
	nextWakeTime = osKernelGetTickCount();

	//---------------- PDM ----------------//
	//CRITICAL
	// pdm_svc_channel_init(BRAKE_LIGHT);
	// pdm_svc_channel_enable(BRAKE_LIGHT, false);

	// pdm_svc_channel_init(TSSI_RED);
	// pdm_svc_channel_enable(TSSI_RED, false);

	// pdm_svc_channel_init(TSSI_GREEN);
	// pdm_svc_channel_enable(TSSI_GREEN, false);

	// pdm_svc_channel_init(RTD_BUZZER);
	// pdm_svc_channel_enable(RTD_BUZZER, false);

	pdm_svc_channel_init(FRONT_CONTROLLER);
	pdm_svc_channel_enable(FRONT_CONTROLLER, true);
	pdm_svc_channel_set_duty(FRONT_CONTROLLER, 100);

	pdm_svc_channel_init(VBATT_SW_2);
	pdm_svc_channel_enable(VBATT_SW_2, true);
	pdm_svc_channel_set_duty(VBATT_SW_2, 100);


	pdm_svc_channel_init(ACULV);
	pdm_svc_channel_enable(ACULV, true);

	pdm_svc_channel_init(IMD);
	pdm_svc_channel_enable(IMD, true);

	// actually bamocar (for hybrid)
	pdm_svc_channel_enable(TRACTIVE_PUMP_1, true);
	pdm_svc_channel_set_duty(TRACTIVE_PUMP_1, 100);
	pdm_svc_channel_init(TRACTIVE_PUMP_1);

	pdm_svc_channel_enable(TRACTIVE_PUMP_2, false);
	pdm_svc_channel_set_duty(TRACTIVE_PUMP_2, 100);
	pdm_svc_channel_init(TRACTIVE_PUMP_2);

	//---------------- MCU ----------------//
	mcu_svc_hsd_channel_enable(BAMOCAR_RFE, true);



	//---------------- TCU ----------------//
	mcu_svc_analog_init();
	mcu_svc_analog_start(BATT_HIGHEST_TEMP);
	mcu_svc_analog_start(BATT_LOWEST_VOLTAGE);

	tcu_data_init();

	tcu_svc_can_route_init();


	//---------------- ACCUMULATOR ----------------//
	acu_data_init();






	//---------------- ACU ----------------//
	 acu_svc_can_route_init();


	//---------------- REAR CONTROL  ----------------//
	rco_data_init();
	rco_svc_tssi_init();
	rco_svc_reset_init();
	
}

void task_fast_loop(void)
{
	nextWakeTime += period;

	//---------------- PDM ----------------//
	//only for updating vnf watchdog for now
	//TODO is there a better way to do this?
	pdm_svc_channel_update(BRAKE_LIGHT);
	pdm_svc_channel_update(TSSI_RED);
	pdm_svc_channel_update(TSSI_GREEN);
	pdm_svc_channel_update(RTD_BUZZER);
	pdm_svc_channel_update(ACULV);
	pdm_svc_channel_update(FRONT_CONTROLLER);
	pdm_svc_channel_update(IMD);

	pdm_svc_channel_update(TRACTIVE_FAN_1);


	//---------------- REAR CONTROL ----------------//
	rco_svc_brake_light_update();
	rco_svc_buzzer_update();
	rco_svc_tssi_update();
	rco_svc_reset_button_update();
	rco_svc_can_tx_rco_data();
	//---------------- ACCUMULATOR ----------------//
	//acu_svc_set_acu_fault_timeout();


	osDelayUntil(nextWakeTime);
	
}
