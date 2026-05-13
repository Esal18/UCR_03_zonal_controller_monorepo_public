#include "task_manager.h"
#include "tcu_app_state_manager.h"
#include "can_typ_common.h"
#include "can_config.h"
#include "ucr_03.h"
#include "can_svc_can.h"
#include "tcu_svc_logging.h"
#include "tcu_data.h"
#include "mco_svc_bamocar.h"
#include "tcu_svc_fault.h"
#include "cmsis_os2.h"
#include "mco_svc_bamocar_regs.h"

#include "tcu_app_state_manager.h"

static float g_requested_torque = 0;

static const uint32_t period = 50;
static uint32_t nextWakeTime;

void task_manager_init(void)
{
	nextWakeTime = osKernelGetTickCount();
	tcu_app_state_machine_init();
	mco_svc_bamocar_init();
	com_svc_can_init();
}

void task_manager_loop(void)
{
	nextWakeTime += period;
	osDelayUntil(nextWakeTime);


	//---------------- TCU ----------------//
	tcu_svc_fault_check_apps_plausibility();
	tcu_svc_fault_check_apps_bse_plausibility();
	tcu_svc_fault_check_apps_sensor_range();
	tcu_svc_fault_check_bse_sensor_range();

	tcu_app_state_machine_step();



	tcu_svc_can_tx_front_tcu_state();

	//---------------- BAMOCAR ----------------//
	g_requested_torque = tcu_data_get_apps_percent();

	if (tcu_data_get_fault_active())
	{
		g_requested_torque = 0.0f;
	}
	if (g_requested_torque < 3.0f)
	{
		g_requested_torque = 0.0f;
	}

	if (g_requested_torque > 100.0f)
	{
		g_requested_torque = 100.0f;
	}
	if (tcu_app_state_machine_get_state() != TCU_APP_STATE_READY_TO_DRIVE)
	{
		g_requested_torque = 0.0f;
	}

	
	mco_svc_bamocar_set_torque_percent(g_requested_torque);

}
