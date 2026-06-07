#!/bin/bash
# Record calibration bag on Raspberry Pi
# Requires: camera running, MAVROS connected to flight controller
# Usage: bash record_calibration_bag.sh

echo "Starting calibration bag recording..."
echo "Move the camera+IMU assembly through excitation motions"
echo "Include rotations around all axes and translations"
echo "Press Ctrl+C to stop recording"

source /opt/ros/jazzy/setup.bash
export ROS_DOMAIN_ID=0
export LD_LIBRARY_PATH=/usr/local/lib/aarch64-linux-gnu:$LD_LIBRARY_PATH

ros2 bag record \
  /camera/image_raw \
  /mavros/imu/data \
  -o ~/calibration_bag \
  --max-bag-duration 120
