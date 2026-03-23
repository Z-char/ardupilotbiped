#include "Biped.h"

/*
  ArduBiped parameter definitions

  This is intentionally minimal. The first milestone is only to provide a
  compileable manual-only SITL target that can emit servo outputs.
*/

const AP_Param::Info Biped::var_info[] = {
    // @Param: FORMAT_VERSION
    // @DisplayName: Eeprom format version number
    // @Description: This value is incremented when changes are made to the eeprom format
    // @User: Advanced
    GSCALAR(format_version, "FORMAT_VERSION", 1),

    // @Param: LOG_BITMASK
    // @DisplayName: Log bitmask
    // @Description: Bitmap of what log types to enable in the on-board logger
    // @User: Advanced
    GSCALAR(log_bitmask, "LOG_BITMASK", 0),

    // @Param: INITIAL_MODE
    // @DisplayName: Initial biped mode
    // @Description: Mode entered on boot
    // @Values: 0:Manual
    // @User: Advanced
    GSCALAR(initial_mode, "INITIAL_MODE", (int8_t)Biped::ModeNumber::MANUAL),

    // @Group: SCHED_
    // @Path: ../libraries/AP_Scheduler/AP_Scheduler.cpp
    GOBJECT(scheduler, "SCHED_", AP_Scheduler),

    // @Group: AHRS_
    // @Path: ../libraries/AP_AHRS/AP_AHRS.cpp
    GOBJECT(ahrs, "AHRS_", AP_AHRS),

    // @Group: INS
    // @Path: ../libraries/AP_InertialSensor/AP_InertialSensor.cpp
    GOBJECT(ins, "INS", AP_InertialSensor),

    // @Group: 
    // @Path: Parameters.cpp
    GOBJECT(g2, "", ParametersG2),

    AP_VAREND
};

const AP_Param::GroupInfo ParametersG2::var_info[] = {
    // @Group: SERVO
    // @Path: ../libraries/SRV_Channel/SRV_Channels.cpp
    AP_SUBGROUPINFO(servo_channels, "SERVO", 1, ParametersG2, SRV_Channels),

    // @Group: RC
    // @Path: ../libraries/RC_Channel/RC_Channels_VarInfo.h
    AP_SUBGROUPINFO(rc_channels, "RC", 2, ParametersG2, RC_Channels_Biped),

    AP_GROUPEND
};

ParametersG2::ParametersG2(void)
{
}
