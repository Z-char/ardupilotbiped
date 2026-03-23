#pragma once

#include <AP_Common/AP_Common.h>
#include <AP_Param/AP_Param.h>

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
    };

    AP_Int16 format_version;
    AP_Int8 initial_mode;
    AP_Int32 log_bitmask;
};
