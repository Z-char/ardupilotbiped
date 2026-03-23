#include "Biped.h"

#include "RC_Channel_Biped.h"

#define RC_CHANNELS_SUBCLASS RC_Channels_Biped
#define RC_CHANNEL_SUBCLASS RC_Channel_Biped

#include <RC_Channel/RC_Channels_VarInfo.h>

int8_t RC_Channels_Biped::flight_mode_channel_number() const
{
    return 0;
}

bool RC_Channels_Biped::in_rc_failsafe() const
{
    return false;
}

bool RC_Channels_Biped::has_valid_input() const
{
    return RC_Channels::has_valid_input();
}

RC_Channel *RC_Channels_Biped::get_arming_channel(void) const
{
    return nullptr;
}
