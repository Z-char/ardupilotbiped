#pragma once

#include <RC_Channel/RC_Channel.h>

class RC_Channel_Biped : public RC_Channel
{
};

class RC_Channels_Biped : public RC_Channels
{
public:
    bool in_rc_failsafe() const override;
    bool has_valid_input() const override;

    RC_Channel *get_arming_channel(void) const override;

    RC_Channel_Biped obj_channels[NUM_RC_CHANNELS];

    RC_Channel_Biped *channel(const uint8_t chan) override
    {
        if (chan >= NUM_RC_CHANNELS) {
            return nullptr;
        }
        return &obj_channels[chan];
    }

private:
    int8_t flight_mode_channel_number() const override;
};
