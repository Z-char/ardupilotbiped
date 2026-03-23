#include "GCS_Biped.h"

#include <stdio.h>

extern const AP_HAL::HAL& hal;

void GCS_Biped::send_textv(MAV_SEVERITY severity, const char *fmt, va_list arg_list, mavlink_channel_mask_t dest_bitmask)
{
    DEV_PRINTF("TOGCS: ");
    hal.console->vprintf(fmt, arg_list);
    DEV_PRINTF("\n");
}
