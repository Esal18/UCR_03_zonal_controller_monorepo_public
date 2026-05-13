#ifndef DRIVER_TCU_DRV_PEDAL_SENSOR_H_
#define DRIVER_TCU_DRV_PEDAL_SENSOR_H_

#include <stdint.h>
#include <stdbool.h>
#include "com_typ_common.h"
#include "stm32h7xx_hal.h"
#include "mcu_config.h"
#include "mcu_config_pinout.h"

#define MCU_MAX_ADC_CHANNELS 16U

/*============================================================================*/
/* Initialization                                                             */
/*============================================================================*/

status_t analog_driver_init(void);

int tcu_analog_sensor_init(const analog_hw_t *hw, const mcu_analog_settings_t *settings);

status_t tcu_analog_start_adc(const analog_hw_t *hw);

status_t tcu_drv_pedal_stop(void);

/*============================================================================*/
/* Raw ADC Access                                                             */
/*============================================================================*/

status_t tcu_drv_analog_read_raw(const analog_hw_t *hw, uint16_t *adc_value);

status_t tcu_drv_analog_driver_init(void);

int tcu_drv_analog_init(const analog_hw_t *hw, const mcu_analog_settings_t *settings);

status_t tcu_drv_analog_start_adc(const analog_hw_t *hw);

typedef struct
{
    ADC_HandleTypeDef *handle;
    bool calibrated;
    bool dma_started;
} adc_instance_state_t;

#endif /* DRIVER_TCU_DRV_PEDAL_SENSOR_H_ */
