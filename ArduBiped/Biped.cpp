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
   Minimal ArduBiped vehicle scaffold.
*/

#include "Biped.h"

#include <AP_Avoidance/AP_Avoidance.h>

#define FORCE_VERSION_H_INCLUDE
#include "version.h"
#undef FORCE_VERSION_H_INCLUDE

const AP_HAL::HAL& hal = AP_HAL::get_HAL();

constexpr int8_t Biped::_failsafe_priorities[];

#define SCHED_TASK(func, rate_hz, _max_time_micros, _priority) SCHED_TASK_CLASS(Biped, &biped, func, rate_hz, _max_time_micros, _priority)

const AP_Scheduler::Task Biped::scheduler_tasks[] = {
    SCHED_TASK(ahrs_update,   400, 400,  6),
    SCHED_TASK(manual_update, 100, 100, 12),
    SCHED_TASK(servo_output,  100, 200, 15),
    SCHED_TASK_CLASS(GCS, (GCS *)&biped.gcs(), update_receive, 400, 180, 18),
    SCHED_TASK_CLASS(GCS, (GCS *)&biped.gcs(), update_send,    400, 550, 21),
};

#if HAL_LOGGING_ENABLED
const LogStructure Biped::log_structure[] = {
    LOG_COMMON_STRUCTURES,
};

uint8_t Biped::get_num_log_structures() const
{
    return ARRAY_SIZE(log_structure);
}
#endif

Biped::Biped(void) :
    AP_Vehicle(),
    param_loader(var_info)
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

    SRV_Channels::set_default_function(CH_1, SRV_Channel::k_none);
    SRV_Channels::set_default_function(CH_2, SRV_Channel::k_none);
    SRV_Channels::set_default_function(CH_3, SRV_Channel::k_none);
    SRV_Channels::set_default_function(CH_4, SRV_Channel::k_none);
    SRV_Channels::set_default_function(CH_5, SRV_Channel::k_none);
    SRV_Channels::set_default_function(CH_6, SRV_Channel::k_none);
}

void Biped::set_control_channels(void)
{
    SRV_Channels::upgrade_parameters();
    AP::srv().enable_aux_servos();
}

void Biped::init_ardupilot()
{
    load_parameters();
    set_control_channels();
    notify.init();
    battery.init();
    barometer.init();
    gps.init();
    AP::compass().init();
    startup_INS();
    if (!set_mode(g.initial_mode, ModeReason::INITIALISED)) {
        set_mode((uint8_t)ModeNumber::MANUAL, ModeReason::INITIALISED);
    }
}

bool Biped::set_mode(const uint8_t new_mode, ModeReason)
{
    if (new_mode != (uint8_t)ModeNumber::MANUAL) {
        return false;
    }
    control_mode = ModeNumber::MANUAL;
    control_mode_reason = ModeReason::INITIALISED;
    return true;
}

uint32_t Biped::get_available_mode_enabled_mask() const
{
    return (1U << (uint8_t)ModeNumber::MANUAL);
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

void Biped::startup_INS()
{
    ahrs.init();
    ahrs.set_vehicle_class(AP_AHRS::VehicleClass::GROUND);
    ins.init(scheduler.get_loop_rate_hz());
    ahrs.reset();
}

void Biped::manual_update()
{
    set_likely_flying(false);
}

void Biped::servo_output()
{
    SRV_Channels::calc_pwm();
    auto &srv = AP::srv();
    srv.cork();
    SRV_Channels::output_ch_all();
    srv.push();
}

Biped biped;
AP_Vehicle& vehicle = biped;

AP_HAL_MAIN_CALLBACKS(&biped);

#if AP_ADSB_AVOIDANCE_ENABLED
AP_Avoidance *AP::ap_avoidance()
{
    return nullptr;
}
#endif
