# SAR Drone Perception Pipeline

A ROS 2 perception pipeline for Search-and-Rescue drone operations.
Includes camera-IMU calibration, Visual-Inertial SLAM, and victim detection.

## System Requirements
- ROS 2 Humble (VM/PC) or ROS 2 Jazzy (Raspberry Pi 5)
- ORB-SLAM3
- YOLOv8 (Ultralytics)
- Kalibr (Docker)
- Python 3.10+

## Hardware
- Raspberry Pi 5
- IMX708 Camera (Pi Camera Module 3)
- PX4 FMU v6X Flight Controller
- Hailo AI-HAT+

## Repository Structure
```
sar_drone_pipeline/
├── README.md                    # This file
├── config/                      # Configuration files
│   ├── camera_intrinsics.yaml   # Camera intrinsic parameters
│   ├── imu_params.yaml          # IMU noise parameters
│   ├── aprilgrid.yaml           # Calibration target config
│   └── EuRoC.yaml               # ORB-SLAM3 EuRoC settings
├── calibration/                 # Calibration scripts and results
│   ├── README.md
│   ├── kalibr_out-camchain-imucam.yaml  # Camera-IMU extrinsics result
│   └── record_calibration_bag.sh        # Script to record calibration data
├── slam/                        # ORB-SLAM3 ROS 2 wrapper
│   ├── README.md
│   ├── orbslam3_ros2_node.cpp   # Main SLAM node
│   └── CMakeLists.txt
├── detection/                   # YOLOv8 victim detection
│   ├── README.md
│   ├── yolo_ros2_node.py        # ROS 2 YOLO detector node
│   ├── train_yolo.py            # Training script
│   └── evaluate_yolo.py         # Evaluation script
└── docs/                        # Documentation and results
    ├── SAR_Drone_Perception_Report.pdf
    ├── map_with_victims.png     # Final map with victim locations
    └── trajectory.png           # SLAM trajectory visualization
    └── visualize_map.py         # Map visualization script
```

## Quick Start

### 1. Camera-IMU Calibration
```bash
# Record calibration bag (on Pi)
bash calibration/record_calibration_bag.sh

# Convert to ROS 1 format
rosbags-convert --src calibration_bag --dst kalibr_out.bag --dst-typestore ros1_noetic

# Run Kalibr in Docker
docker run --rm -v ~/:/data kalibr_local bash -c \
  "source /opt/ros/noetic/setup.bash && \
   source /catkin_ws/devel/setup.bash && \
   /catkin_ws/devel/lib/kalibr/kalibr_calibrate_imu_camera \
   --bag /data/kalibr_out.bag \
   --cam /data/config/camera_intrinsics.yaml \
   --imu /data/config/imu_params.yaml \
   --target /data/config/aprilgrid.yaml"
```

### 2. Run VI-SLAM
```bash
# Terminal 1: Play dataset
source /opt/ros/humble/setup.bash
ros2 bag play Datasets/V1_01_mcap --rate 0.5

# Terminal 2: Run ORB-SLAM3
source /opt/ros/humble/setup.bash
source ~/orbslam_ws/install/setup.bash
export ROS_DOMAIN_ID=0
ros2 run orbslam3_ros2 orbslam3_ros2_node
```

### 3. Run Victim Detection
```bash
# Terminal 3: Run YOLO detector
source /opt/ros/humble/setup.bash
source ~/yolov8_env/bin/activate
python3 detection/yolo_ros2_node.py
```

### 4. Visualize Results
```bash
python3 docs/visualize_map.py
```

## Results Summary
| Component | Result |
|-----------|--------|
| Camera-IMU Reprojection Error | 4.07 px |
| SLAM Keyframes | 296 |
| Trajectory Length | 5.83 m |
| YOLOv8 mAP50 (all) | 97.6% |
| YOLOv8 mAP50 (Lying_Person) | 99.5% |

