#pragma once

#include <AP_Common/AP_Common.h>
#include <AP_Param/AP_Param.h>

#include "RC_Channel_Biped.h"

#define AP_PARAM_VEHICLE_NAME biped

class Parameters {
public:
    static const uint16_t k_format_version = 1;

    enum {
        k_param_format_version = 0,
        k_param_scheduler,
        k_param_initial_mode = 10,
        k_param_log_bitmask = 40,
        k_param_ahrs = 50,
        k_param_ins,
        k_param_g2 = 60,
    };

    AP_Int16 format_version;
    AP_Int8 initial_mode;
    AP_Int32 log_bitmask;
};

class ParametersG2 {
public:
    ParametersG2(void);

    static const struct AP_Param::GroupInfo var_info[];

    RC_Channels_Biped rc_channels;
    SRV_Channels servo_channels;
};
