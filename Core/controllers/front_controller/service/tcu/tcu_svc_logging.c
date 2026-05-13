#include "can_svc_can.h"
#include "tcu_data.h"

//TODO should this be called logging or can tx or something similar?

void tcu_svc_can_tx_apps_data()
{
    can_msg_t msg;
    msg.channel = CAN1;
	msg.id = APPS_CAN_ID;
	msg.dlc = 32;

    tcu_apps_data_t apps_data;
    tcu_data_get_apps(&apps_data);

    struct ucr_03_apps_t apps_can_msg;
    apps_can_msg.apps1_percent_travel = apps_data.sensor1.percent;
    apps_can_msg.apps2_percent_travel = apps_data.sensor2.percent;
    apps_can_msg.torque_percent = apps_data.pedal_percent;
    apps_can_msg.apps_fault = (apps_data.sensor1.validity | apps_data.sensor2.validity);
    ucr_03_apps_pack(msg.data, &apps_can_msg, msg.dlc);

    com_svc_can_transmit(&msg);
}

void tcu_svc_can_tx_bse_data()
{
    can_msg_t msg;
    msg.channel = CAN1;
	msg.id = FRONT_BSE_CAN_ID;
	msg.dlc = 5;

    tcu_bse_data_t bse_data;
    tcu_data_get_bse(&bse_data);

    struct ucr_03_front_bse_t front_bse_data_can_msg;
    front_bse_data_can_msg.braking_active = bse_data.is_braking;
    front_bse_data_can_msg.hard_braking_active = bse_data.is_hard_braking;
    front_bse_data_can_msg.front_bse_pressure_psi = bse_data.pressure_psi;
    ucr_03_front_bse_pack(msg.data, &front_bse_data_can_msg, msg.dlc);

    com_svc_can_transmit(&msg);
}

void tcu_svc_can_tx_motor_data()
{
    can_msg_t msg;
    msg.channel = CAN1;
	msg.id = MOTOR_DATA_CAN_ID;
	msg.dlc = 32;

    tcu_motor_data_t motor_data;
    tcu_data_get_motor(&motor_data);

    struct ucr_03_motor_data_t motor_data_can_msg;
    motor_data_can_msg.active_current = 0.0f;
    motor_data_can_msg.dc_link_voltage = 0.0f;
    motor_data_can_msg.inverter_temp_c = motor_data.inverter_temp_c;
    motor_data_can_msg.motor_rpm = motor_data.rpm;
    motor_data_can_msg.motor_temp_c = motor_data.motor_temp_c;
    motor_data_can_msg.reactive_current = 0.0f;
    motor_data_can_msg.torque_actual = 0.0f;
    ucr_03_motor_data_pack(msg.data, &motor_data_can_msg, msg.dlc);

    com_svc_can_transmit(&msg);
}


void tcu_svc_can_tx_front_tcu_state()
{
	can_msg_t msg; 
	msg.channel = CAN1;
	msg.id = FRONT_CONTROLLER_STATE_CAN_ID;
	msg.dlc = 1;

	struct ucr_03_front_controller_state_t front_controller_state;
	front_controller_state.state = tcu_app_state_machine_get_state();
	ucr_03_front_controller_state_pack(msg.data, &front_controller_state, msg.dlc);

	com_svc_can_transmit(&msg);
}
