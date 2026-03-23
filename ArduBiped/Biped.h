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
   main Biped class, containing all vehicle specific state
*/
#pragma once

#include <AP_Common/AP_Common.h>
#include <AP_HAL/AP_HAL.h>
#include <AP_Param/AP_Param.h>
#include <AP_Scheduler/AP_Scheduler.h>
#include <AP_Vehicle/AP_Vehicle.h>

#include "Parameters.h"
#include "mode.h"

class Biped : public AP_Vehicle {
public:
    friend class Mode;
    friend class ModeInitializing;
    friend class ModeManual;
    friend class ModeStand;
    friend class Parameters;

    Biped(void);

    static const AP_Param::Info var_info[];
    static const AP_Scheduler::Task scheduler_tasks[];

    void get_scheduler_tasks(const AP_Scheduler::Task *&tasks,
                             uint8_t &task_count,
                             uint32_t &log_bit) override;

    const AP_Int32 &get_log_bitmask() override { return g.log_bitmask; }

    void load_parameters(void) override;
    void set_control_channels(void) override;
    void init_ardupilot() override;
    bool set_mode(const uint8_t new_mode, ModeReason reason) override;
    uint8_t get_mode() const override { return (uint8_t)control_mode->mode_number(); }
    bool current_mode_requires_mission() const override { return false; }
    uint32_t get_available_mode_enabled_mask() const override;
    bool get_wp_distance_m(float &distance) const override;
    bool get_wp_bearing_deg(float &bearing) const override;
    bool get_wp_crosstrack_error_m(float &xtrack_error) const override;

private:
    AP_Param param_loader;
    Parameters g;

    Mode *control_mode;
    ModeInitializing mode_initializing;
    ModeManual mode_manual;
    ModeStand mode_stand;

    void ahrs_update();
    void update_current_mode();
    void set_servos();
};

extern Biped biped;
