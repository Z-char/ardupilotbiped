#pragma once

#include <AP_Common/AP_Common.h>

#define AP_PARAM_VEHICLE_NAME biped

class Parameters {
public:
    static const uint16_t k_format_version = 1;

    enum {
        k_param_format_version = 0,
        k_param_scheduler,
        k_param_initial_mode = 10,
        k_param_mode1,
        k_param_mode2,
        k_param_mode3,
        k_param_mode4,
        k_param_mode5,
        k_param_mode6,
        k_param_log_bitmask = 40,
        k_param_ahrs = 50,
        k_param_ins,
        k_param_compass,
        k_param_barometer,
    };

    AP_Int16 format_version;
    AP_Int8 initial_mode;
    AP_Int8 mode1;
    AP_Int8 mode2;
    AP_Int8 mode3;
    AP_Int8 mode4;
    AP_Int8 mode5;
    AP_Int8 mode6;
    AP_Int32 log_bitmask;
};
