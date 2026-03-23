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
   This is the initial ArduBiped firmware scaffold.

   The purpose of this file is to establish a Rover-style vehicle layout
   early, before the first balance and gait controllers are implemented.

   Please contribute your ideas! See https://ardupilot.org/dev for details
*/

#include "Biped.h"

#define FORCE_VERSION_H_INCLUDE
#include "version.h"
#undef FORCE_VERSION_H_INCLUDE

const AP_HAL::HAL& hal = AP_HAL::get_HAL();

#define SCHED_TASK(func, rate_hz, _max_time_micros, _priority) SCHED_TASK_CLASS(Biped, &biped, func, rate_hz, _max_time_micros, _priority)

const AP_Scheduler::Task Biped::scheduler_tasks[] = {
    SCHED_TASK(ahrs_update,         400,    400,   6),
    SCHED_TASK(update_current_mode, 400,    200,  12),
    SCHED_TASK(set_servos,          400,    200,  15),
};

Biped::Biped(void) :
    AP_Vehicle(),
    param_loader(var_info),
    control_mode(&mode_initializing)
{
}

void Biped::get_scheduler_tasks(const AP_Scheduler::Task *&tasks,
                                uint8_t &task_count,
                                uint32_t &log_bit)
{
    tasks = &scheduler_tasks[0];
    task_count = ARRAY_SIZE(scheduler_tasks);
    log_bit = MASK_LOG_PM;
}

void Biped::load_parameters(void)
{
    AP_Param::setup_sketch_defaults();
    AP_Param::load_all();
}

void Biped::set_control_channels(void)
{
    // TODO: Bind manual input channels for hips, knees, ankles and posture control.
}

void Biped::init_ardupilot()
{
    load_parameters();
    set_control_channels();
}

bool Biped::set_mode(const uint8_t new_mode, ModeReason)
{
    Mode *new_control_mode = nullptr;

    switch ((Mode::Number)new_mode) {
    case Mode::Number::MANUAL:
        new_control_mode = &mode_manual;
        break;
    case Mode::Number::STAND:
        new_control_mode = &mode_stand;
        break;
    case Mode::Number::INITIALISING:
        new_control_mode = &mode_initializing;
        break;
    }

    if (new_control_mode == nullptr) {
        return false;
    }

    if (!new_control_mode->enter()) {
        return false;
    }

    if (control_mode != nullptr) {
        control_mode->exit();
    }
    control_mode = new_control_mode;
    return true;
}

uint32_t Biped::get_available_mode_enabled_mask() const
{
    return (1U << (uint8_t)Mode::Number::MANUAL) |
           (1U << (uint8_t)Mode::Number::STAND);
}

bool Biped::get_wp_distance_m(float &distance) const
{
    distance = 0.0f;
    return false;
}

bool Biped::get_wp_bearing_deg(float &bearing) const
{
    bearing = 0.0f;
    return false;
}

bool Biped::get_wp_crosstrack_error_m(float &xtrack_error) const
{
    xtrack_error = 0.0f;
    return false;
}

void Biped::ahrs_update()
{
    ahrs.update();
}

void Biped::update_current_mode()
{
    if (control_mode != nullptr) {
        control_mode->update();
    }
}

void Biped::set_servos()
{
    // TODO: Push the current joint targets to six servo outputs.
}

Biped biped;
AP_Vehicle& vehicle = biped;

AP_HAL_MAIN_CALLBACKS(&biped);
