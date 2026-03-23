# ArduBiped Manual Control (Current Minimal Path)

This note describes what "manual control" means for the current ArduBiped scaffold.

## What Works Right Now

Current ArduBiped can:

- start as a SITL vehicle
- receive Gazebo JSON state
- send servo/PWM outputs to the Gazebo ArduPilot plugin
- drive the six configured joint channels

Current ArduBiped does **not** yet have:

- RC stick mapping
- joystick/manual input handling
- a Biped-specific MAVLink command interface
- stand / walk / gait logic

So the current manual-control method is:

1. start SITL + Gazebo
2. connect with MAVProxy
3. directly command `SERVO1..SERVO6`

This is a PWM/joint test path, not a finished pilot-control path.

## Start The Stack

From this workspace:

```bash
fish local/run_simple_biped.fish --skip-sync-build
```

Notes:

- `--skip-sync-build` now also passes `-N` to `sim_vehicle.py`, so it skips the internal rebuild too.
- This assumes `../ardupilot/build/sitl/bin/ardubiped` already exists and is current enough for your test.

## Joint Mapping

The Gazebo model maps ArduPilot output channels 0..5 to six joints in [model.sdf](/home/charlie/Projects/ardupilotbiped/gazebo/models/simple_biped/model.sdf):

- `SERVO1` -> `left_hip`
- `SERVO2` -> `left_knee`
- `SERVO3` -> `left_ankle`
- `SERVO4` -> `right_hip`
- `SERVO5` -> `right_knee`
- `SERVO6` -> `right_ankle`

The configured PWM range is `1100..1900`.

## One-Time Parameter Setup

For direct MAVLink servo commands, set the first six outputs to `Disabled(0)` so they can be driven by `servo set` / `DO_SET_SERVO`.

In the MAVProxy console:

```text
param set SERVO1_FUNCTION 0
param set SERVO2_FUNCTION 0
param set SERVO3_FUNCTION 0
param set SERVO4_FUNCTION 0
param set SERVO5_FUNCTION 0
param set SERVO6_FUNCTION 0
```

Optional neutral starting point:

```text
servo set 1 1500
servo set 2 1500
servo set 3 1500
servo set 4 1500
servo set 5 1500
servo set 6 1500
```

## Manual Joint Test From MAVProxy

Examples:

```text
servo set 1 1700
servo set 1 1300

servo set 2 1800
servo set 2 1200

servo set 4 1700
servo set 5 1800
servo set 6 1300
```

Recommended test pattern:

1. move one joint at a time
2. stay inside `1100..1900`
3. return the joint to `1500` before moving the next one

## If `servo set` Is Not Available

MAVProxy `servo set <channel> <pwm>` is just a convenience wrapper around `MAV_CMD_DO_SET_SERVO`.

If needed, use another MAVLink client that can send:

- `MAV_CMD_DO_SET_SERVO`
- param 1 = servo channel number, starting from `1`
- param 2 = pwm value

## Current Limitations

- `MANUAL` mode exists, but it does not yet map pilot input to joints.
- There is no balancing logic, so large commands can easily topple the model.
- There is no Biped-specific safety layer yet beyond the normal ArduPilot/Gazebo plumbing.
- This path is best used to prove "channel N moves joint N" before adding a real control interface.

## Suggested First Test

After startup:

```text
param set SERVO1_FUNCTION 0
param set SERVO2_FUNCTION 0
param set SERVO3_FUNCTION 0
param set SERVO4_FUNCTION 0
param set SERVO5_FUNCTION 0
param set SERVO6_FUNCTION 0

servo set 1 1600
servo set 1 1500
servo set 4 1600
servo set 4 1500
```

If those two hip joints move in Gazebo, the current minimal manual-control path is working as designed.
