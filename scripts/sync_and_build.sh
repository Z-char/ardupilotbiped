#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ARDUPILOT_DIR="${ROOT_DIR}/../../ardupilot"
GAZEBO_DIR="${ROOT_DIR}/../../ardupilot_gazebo"

if not test -d "$ARDUPILOT_DIR"
    echo "[error] ardupilot directory not found: $ARDUPILOT_DIR"
    exit 1
end

if not test -d "$GAZEBO_DIR"
    echo "[error] gazebo directory not found: $GAZEBO_DIR"
    exit 1
end

echo "[sync] workspace: ${ROOT_DIR}"
echo "[sync] ardupilot: ${ARDUPILOT_DIR}"
echo "[sync] gazebo: ${GAZEBO_DIR}"

# to create folders
mkdir -p "${ARDUPILOT_DIR}/ArduBiped"
mkdir -p "${GAZEBO_DIR}/models/simple_biped"
mkdir -p "${GAZEBO_DIR}/worlds"
mkdir -p "${GAZEBO_DIR}/config"

# sync to there
rsync -a --delete "${ROOT_DIR}/ArduBiped/" "${ARDUPILOT_DIR}/ArduBiped/"
rsync -a --delete "${ROOT_DIR}/gazebo/models/simple_biped/" "${GAZEBO_DIR}/models/simple_biped/"
cp "${ROOT_DIR}/gazebo/worlds/simple_biped_world.sdf" "${GAZEBO_DIR}/worlds/simple_biped_world.sdf"
cp "${ROOT_DIR}/config/simple_biped_lua.parm" "${GAZEBO_DIR}/config/simple_biped_lua.parm"

# configure sitl
echo "[build] configuring SITL"
cd "${ARDUPILOT_DIR}"
./waf configure --board sitl

# build the target
echo "[build] building ardubiped target"
./waf --targets bin/ardubiped
