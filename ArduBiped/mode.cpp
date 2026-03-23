#include "Biped.h"

Mode::Mode() :
    ahrs(biped.ahrs),
    g(biped.g)
{
}

bool Mode::enter()
{
    return _enter();
}

void Mode::exit()
{
    _exit();
}

void ModeInitializing::update()
{
    // Placeholder for boot-time pose setup and estimator readiness checks.
}
