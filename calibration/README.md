# Calibration

## Camera Intrinsics
Performed using ROS 2 camera_calibration with AprilGrid target.
Results saved in: ../config/camera_intrinsics.yaml

## Camera-IMU Extrinsics
Performed using Kalibr in Docker on Ubuntu 22.04 VM.

### Results
- kalibr_out-camchain-imucam.yaml: Camera-IMU transformation matrix
- Reprojection error: 4.07 pixels
- Time offset: 1.58e-05 seconds

### Reproduce
1. Record calibration bag:
   bash record_calibration_bag.sh

2. Convert to ROS 1 format:
   rosbags-convert --src calibration_bag --dst kalibr_out.bag --dst-typestore ros1_noetic

3. Run Kalibr:
   docker run --rm -v ~/:/data kalibr_local bash -c \
     "source /opt/ros/noetic/setup.bash && \
      source /catkin_ws/devel/setup.bash && \
      /catkin_ws/devel/lib/kalibr/kalibr_calibrate_imu_camera \
      --bag /data/kalibr_out.bag \
      --cam /data/config/camera_intrinsics.yaml \
      --imu /data/config/imu_params.yaml \
      --target /data/config/aprilgrid.yaml"
