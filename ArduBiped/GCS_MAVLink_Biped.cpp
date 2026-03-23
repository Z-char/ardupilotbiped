#include "Biped.h"

#include "GCS_MAVLink_Biped.h"

uint8_t GCS_MAVLINK_Biped::base_mode() const
{
    uint8_t mode = MAV_MODE_FLAG_CUSTOM_MODE_ENABLED;
    mode |= MAV_MODE_FLAG_MANUAL_INPUT_ENABLED;
    return mode;
}

MAV_STATE GCS_MAVLINK_Biped::vehicle_system_status() const
{
    return MAV_STATE_STANDBY;
}

void GCS_MAVLINK_Biped::send_nav_controller_output() const
{
}

void GCS_MAVLINK_Biped::send_pid_tuning()
{
}

uint8_t GCS_MAVLINK_Biped::send_available_mode(uint8_t) const
{
    return 0;
}

// TODO: add real msg_wind and msg_wheel_distance logic, currently used to make it work
bool GCS_MAVLINK_Biped::try_send_message(enum ap_message id)
{
    switch (id) {

    case MSG_WHEEL_DISTANCE:
        return true;
        break;

    case MSG_WIND:
        return true;
        break;

    default:
        return GCS_MAVLINK::try_send_message(id);
    }
    return true;
}