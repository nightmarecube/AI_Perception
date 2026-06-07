# ORB-SLAM3 ROS 2 Wrapper

## Build
```bash
cd ~/orbslam_ws
colcon build --symlink-install \
  --packages-select orbslam3_ros2 \
  --cmake-args -DCMAKE_BUILD_TYPE=Release \
  --parallel-workers 1 --executor sequential
```

## Run
```bash
source /opt/ros/humble/setup.bash
source ~/orbslam_ws/install/setup.bash
export ROS_DOMAIN_ID=0
ros2 run orbslam3_ros2 orbslam3_ros2_node
```

## Topics
- Subscribed: /cam0/image_raw, /imu0
- Published: /slam/pose, KeyFrameTrajectory.txt (on shutdown)
