#pragma once

#include <GCS_MAVLink/GCS.h>

class GCS_MAVLINK_Biped : public GCS_MAVLINK
{
public:
    using GCS_MAVLINK::GCS_MAVLINK;

protected:
    uint8_t base_mode() const override
    {
        uint8_t mode = MAV_MODE_FLAG_CUSTOM_MODE_ENABLED;
        mode |= MAV_MODE_FLAG_MANUAL_INPUT_ENABLED;
        return mode;
    }

    MAV_STATE vehicle_system_status() const override { return MAV_STATE_STANDBY; }

    void send_nav_controller_output() const override {}
    void send_pid_tuning() override {}
    uint8_t send_available_mode(uint8_t index) const override { return 0; }
};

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

    MAV_TYPE frame_type() const override { return MAV_TYPE_GROUND_ROVER; }
    uint32_t custom_mode() const override { return 0; }
};
