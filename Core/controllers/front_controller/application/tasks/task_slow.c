#include "task_slow.h"
#include "cmsis_os2.h"

#include "mco_svc_bamocar.h"
#include "mco_svc_bamocar_regs.h"

// #include "tcu_svc_logging.h"
// #include "pdm_svc_logging.h"

static const uint32_t period = 100;
static uint32_t nextWakeTime;

void task_slow_init(void)
{
	nextWakeTime = osKernelGetTickCount();
}

void task_slow_loop(void)
{
	nextWakeTime += period;
	osDelayUntil(nextWakeTime);

	/* Motor control — periodic telemetry requests (uncomment when Bamocar is enabled) */
//	mco_svc_bamocar_request_data(BAMOCAR_REG_RPM_ACTUAL, BAMOCAR_REPEAT_ONCE);
//	mco_svc_bamocar_request_data(BAMOCAR_REG_MOTOR_TEMP, BAMOCAR_REPEAT_ONCE);
//	mco_svc_bamocar_request_data(BAMOCAR_REG_INVERTER_TEMP, BAMOCAR_REPEAT_ONCE);
//	mco_svc_bamocar_request_data(BAMOCAR_REG_DC_VOLTAGE, BAMOCAR_REPEAT_ONCE);
//	mco_svc_bamocar_request_data(BAMOCAR_REG_AC_CURRENT, BAMOCAR_REPEAT_ONCE);

	/* PDM — current sensing and fault monitoring (uncomment when services are implemented) */
//	pdm_svc_channel_read_current(...);
//	pdm_svc_channel_get_faults(...);

	/* CAN — telemetry TX (uncomment when logging services are implemented) */
//	tcu_svc_logging_update();
//	pdm_svc_logging_update();
}
