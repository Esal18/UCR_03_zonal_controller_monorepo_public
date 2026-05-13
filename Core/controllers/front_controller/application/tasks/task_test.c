#include "task_test.h"
#include "cmsis_os2.h"
#include "can_svc_can.h"
#include "acu_data.h"

// static uint8_t bms_fault_test = 1;
// static uint8_t imd_fault_test = 1;

static const uint32_t period = 5000;
static uint32_t nextWakeTime;

void task_test_init(void)
{
	nextWakeTime = osKernelGetTickCount();
}

void task_test_loop(void)
{
	nextWakeTime += period;
	osDelayUntil(nextWakeTime);
//
//	//simulate ACULV
//     can_msg_t msg;
//     msg.channel = CAN1;
//	 msg.id = ACCUMULATOR_DATA_CAN_ID;
//	 msg.dlc = 20;
//
//     struct ucr_03_accumulator_data_t accumulator_data;
//	 accumulator_data.battery_current = 100.0;
//	 accumulator_data.battery_power = 200.0;
//	 accumulator_data.battery_voltage = 300.0;
//	 accumulator_data.ts_active = 1;
//	 accumulator_data.ts_voltage = 400.0;
//     ucr_03_accumulator_data_pack(msg.data, &accumulator_data, msg.dlc);
//
//     com_svc_can_transmit(&msg);


//		bms_fault_test = !bms_fault_test;
//		imd_fault_test = !imd_fault_test;
//
//		can_msg_t msg;
//
//		msg.channel = CAN1;
//		msg.id = ACCUMULATOR_FAULT_CAN_ID;
//		msg.dlc = 1;
//
//	    struct ucr_03_accumulator_fault_t accumulator_fault_msg;
//
//		accumulator_fault_msg.bms_fault = bms_fault_test;
//		accumulator_fault_msg.imd_fault = imd_fault_test;
//		ucr_03_accumulator_fault_pack(msg.data, &accumulator_fault_msg, msg.dlc);
//
//	    com_svc_can_transmit(&msg);

}
