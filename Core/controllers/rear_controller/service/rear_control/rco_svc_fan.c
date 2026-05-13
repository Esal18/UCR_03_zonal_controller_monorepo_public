#include "com_typ_common.h"


// status_t tcu_svc_analog_start(mcu_analog_channel_id_t channel_id)
// {
//     status_t status;

//     const mcu_analog_config_t *channel_config = get_channel_config(channel_id);

//     if (channel_config == NULL)
//     {
//         return ERROR_INVALID_PARAM;
//     }
    
//     status = tcu_drv_analog_start_adc(&channel_config->hw);
//     if (status != OK)
//     {
//         return status;
//     }


//     return status;
// }