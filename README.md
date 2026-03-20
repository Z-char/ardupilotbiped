# ardupilotbiped

This folder is the standalone workspace for the ArduBiped GSoC effort.

## Layout

- `ArduBiped/`
  - authoritative source for the new ArduPilot vehicle (biped humanoid)
- `gazebo/`
  - authoritative source for the simple biped Gazebo model and world
- `scripts/`
  - helper scripts to sync back into the upstream repos, build, and run tests
- `references/`
  - copied upstream docs so this folder is self-describing when opened alone

## Workflow

1. Edit files in this workspace only.
2. Copy the current work back into:
   - `{your_path}/ardupilot/ArduBiped`
   - `{your_path}/ardupilot_gazebo/models/simple_biped`
   - `{your_path}/ardupilot_gazebo/worlds/simple_biped_world.sdf`
   - `{your_path}/ardupilot_gazebo/config/simple_biped_lua.parm`
3. See `scripts/run_sample.sh` as a template about how to sync and build.

## Notes

- The `ArduBiped/` folder is still an initial scaffold.
- The build script uses `./waf --targets bin/ardubiped` (have to register this on top level waf first).
- If the top-level ArduPilot integration is incomplete, the build step will fail loudly, which is expected until the vehicle is fully wired in.
