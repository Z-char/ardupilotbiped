#include "Biped.h"

/*
  Manual mode for ArduBiped

  This will be the first operational mode. The intended behaviour is to pass
  pilot or scripting commands straight through to limb-level targets without any
  autonomous balance recovery beyond the actuator layer.
*/

void ModeManual::update()
{
    // TODO: Read pilot/manual intent and map it to per-joint targets.
    // Initial implementation target:
    //  - direct control of hips, knees, ankles
    //  - no gait generation
    //  - no autonomous balance correction
}
