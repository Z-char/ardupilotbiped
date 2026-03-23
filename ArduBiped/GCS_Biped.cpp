#include "Biped.h"

#include "GCS_Biped.h"

extern const AP_HAL::HAL& hal;

void GCS_Biped::send_textv(MAV_SEVERITY, const char *fmt, va_list arg_list, mavlink_channel_mask_t)
{
    DEV_PRINTF("TOGCS: ");
    hal.console->vprintf(fmt, arg_list);
    DEV_PRINTF("\n");
}

MAV_TYPE GCS_Biped::frame_type() const
{
    return MAV_TYPE_GROUND_ROVER;
}

uint32_t GCS_Biped::custom_mode() const
{
    return biped.get_mode();
}
