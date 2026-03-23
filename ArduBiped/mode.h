#pragma once

#include <AP_Common/AP_Common.h>

class AP_AHRS;
class Parameters;

class Mode
{
public:
    enum class Number : uint8_t {
        MANUAL = 0,
        STAND = 1,
        INITIALISING = 16,
    };

    Mode();
    CLASS_NO_COPY(Mode);

    bool enter();
    void exit();

    virtual Number mode_number() const = 0;
    virtual const char *name() const = 0;
    virtual const char *name4() const = 0;
    virtual void update() = 0;

protected:
    virtual bool _enter() { return true; }
    virtual void _exit() { return; }

    class AP_AHRS &ahrs;
    class Parameters &g;
};

class ModeInitializing : public Mode
{
public:
    Number mode_number() const override { return Number::INITIALISING; }
    const char *name() const override { return "INITIALISING"; }
    const char *name4() const override { return "INIT"; }
    void update() override;
};

class ModeManual : public Mode
{
public:
    Number mode_number() const override { return Number::MANUAL; }
    const char *name() const override { return "MANUAL"; }
    const char *name4() const override { return "MANL"; }
    void update() override;
};

class ModeStand : public Mode
{
public:
    Number mode_number() const override { return Number::STAND; }
    const char *name() const override { return "STAND"; }
    const char *name4() const override { return "STND"; }
    void update() override;
};
