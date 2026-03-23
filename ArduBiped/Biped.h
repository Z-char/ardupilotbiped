/*
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
/*
   Minimal ArduBiped vehicle class.
*/
#pragma once

#include <AP_Common/AP_Common.h>
#include <AP_Arming/AP_Arming.h>
#include <AP_BattMonitor/AP_BattMonitor.h>
#include <AP_HAL/AP_HAL.h>
#include <AP_Param/AP_Param.h>
#include <AP_Scheduler/AP_Scheduler.h>
#include <AP_Vehicle/AP_Vehicle.h>
#include <AP_Logger/LogStructure.h>
#include <SRV_Channel/SRV_Channel.h>

#include "defines.h"
#include "GCS_Biped.h"
#include "Parameters.h"

class Biped : public AP_Vehicle {
public:
    friend class Parameters;
    friend class ParametersG2;

    enum class ModeNumber : uint8_t {
        MANUAL = 0,
    };

    Biped(void);

    static const AP_Param::Info var_info[];
    static const AP_Scheduler::Task scheduler_tasks[];
#if HAL_LOGGING_ENABLED
    static const LogStructure log_structure[];
#endif

    void get_scheduler_tasks(const AP_Scheduler::Task *&tasks,
                             uint8_t &task_count,
                             uint32_t &log_bit) override;
    GCS_Biped &gcs() { return _gcs; }
    RC_Channels_Biped &rc() { return g2.rc_channels; }

    const AP_Int32 &get_log_bitmask() override { return g.log_bitmask; }
#if HAL_LOGGING_ENABLED
    const struct LogStructure *get_log_structures() const override { return log_structure; }
    uint8_t get_num_log_structures() const override;
#endif

    void load_parameters(void) override;
    void set_control_channels(void) override;
    void init_ardupilot() override;
    bool set_mode(const uint8_t new_mode, ModeReason reason) override;
    uint8_t get_mode() const override { return (uint8_t)control_mode; }
    bool current_mode_requires_mission() const override { return false; }
    uint32_t get_available_mode_enabled_mask() const override;
    bool get_wp_distance_m(float &distance) const override;
    bool get_wp_bearing_deg(float &bearing) const override;
    bool get_wp_crosstrack_error_m(float &xtrack_error) const override;

private:
    AP_Param param_loader;
    Parameters g;
    ParametersG2 g2;
    SRV_Channels servo_channels;
    GCS_Biped _gcs;
    AP_Arming arming;
    static constexpr int8_t _failsafe_priorities[] = {
        -1,
    };
    AP_BattMonitor battery{
        0,
        FUNCTOR_BIND_MEMBER(&Biped::handle_battery_failsafe, void, const char*, const int8_t),
        _failsafe_priorities
    };

    ModeNumber control_mode = ModeNumber::MANUAL;

    void handle_battery_failsafe(const char *, const int8_t) {}
    void startup_INS();
    void ahrs_update();
    void manual_update();
    void servo_output();
};

extern Biped biped;
