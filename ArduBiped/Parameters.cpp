#include "Biped.h"

/*
  ArduBiped parameter definitions

  This is intentionally minimal. The first milestone is only to establish the
  vehicle folder structure and the initial MANUAL/STAND mode split.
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
    // @CopyValuesFrom: MODE1
    // @User: Advanced
    GSCALAR(initial_mode, "INITIAL_MODE", (int8_t)Mode::Number::MANUAL),

    // @Param: MODE1
    // @DisplayName: Mode1
    // @Values: 0:Manual,1:Stand
    // @Description: Biped mode for switch position 1
    // @User: Standard
    GSCALAR(mode1, "MODE1", (int8_t)Mode::Number::MANUAL),

    // @Param: MODE2
    // @DisplayName: Mode2
    // @CopyValuesFrom: MODE1
    // @Description: Biped mode for switch position 2
    // @User: Standard
    GSCALAR(mode2, "MODE2", (int8_t)Mode::Number::STAND),

    // @Param: MODE3
    // @DisplayName: Mode3
    // @CopyValuesFrom: MODE1
    // @Description: Biped mode for switch position 3
    // @User: Standard
    GSCALAR(mode3, "MODE3", (int8_t)Mode::Number::MANUAL),

    // @Param: MODE4
    // @DisplayName: Mode4
    // @CopyValuesFrom: MODE1
    // @Description: Biped mode for switch position 4
    // @User: Standard
    GSCALAR(mode4, "MODE4", (int8_t)Mode::Number::MANUAL),

    // @Param: MODE5
    // @DisplayName: Mode5
    // @CopyValuesFrom: MODE1
    // @Description: Biped mode for switch position 5
    // @User: Standard
    GSCALAR(mode5, "MODE5", (int8_t)Mode::Number::MANUAL),

    // @Param: MODE6
    // @DisplayName: Mode6
    // @CopyValuesFrom: MODE1
    // @Description: Biped mode for switch position 6
    // @User: Standard
    GSCALAR(mode6, "MODE6", (int8_t)Mode::Number::MANUAL),

    // @Group: SCHED_
    // @Path: ../libraries/AP_Scheduler/AP_Scheduler.cpp
    GOBJECT(scheduler, "SCHED_", AP_Scheduler),

    // @Group: AHRS_
    // @Path: ../libraries/AP_AHRS/AP_AHRS.cpp
    GOBJECT(ahrs, "AHRS_", AP_AHRS),

    // @Group: INS
    // @Path: ../libraries/AP_InertialSensor/AP_InertialSensor.cpp
    GOBJECT(ins, "INS", AP_InertialSensor),

    // @Group: COMPASS_
    // @Path: ../libraries/AP_Compass/AP_Compass.cpp
    GOBJECT(compass, "COMPASS_", Compass),

    // @Group: BARO
    // @Path: ../libraries/AP_Baro/AP_Baro.cpp
    GOBJECT(barometer, "BARO", AP_Baro),

    AP_VAREND
};
