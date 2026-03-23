#pragma once

#include <GCS_MAVLink/GCS.h>

#include "GCS_MAVLink_Biped.h"

class GCS_Biped : public GCS
{
public:
    GCS_MAVLINK_CHAN_METHOD_DEFINITIONS(GCS_MAVLINK_Biped);

protected:
    GCS_MAVLINK_Biped *new_gcs_mavlink_backend(AP_HAL::UARTDriver &uart) override
    {
        return NEW_NOTHROW GCS_MAVLINK_Biped(uart);
    }

private:
    void send_textv(MAV_SEVERITY severity, const char *fmt, va_list arg_list, mavlink_channel_mask_t dest_bitmask) override;

    MAV_TYPE frame_type() const override;
    uint32_t custom_mode() const override;
};
