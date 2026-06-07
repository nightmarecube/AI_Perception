cmake_minimum_required(VERSION 3.8)
project(orbslam3_ros2)

# ========================
# Compiler settings
# ========================
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ========================
# Find ROS2 dependencies
# ========================
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)

# ========================
# Find OpenCV
# ========================
find_package(OpenCV REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
# ========================
# ORB-SLAM3 path (IMPORTANT)
# ========================
set(ORB_SLAM3_DIR /home/nmcube/ORB_SLAM3)

# ========================
# Include directories
# ========================
include_directories(
  ${ORB_SLAM3_DIR}
  ${ORB_SLAM3_DIR}/include
  ${ORB_SLAM3_DIR}/include/CameraModels
  ${ORB_SLAM3_DIR}/Thirdparty
  ${ORB_SLAM3_DIR}/Thirdparty/Sophus
  ${OpenCV_INCLUDE_DIRS}
  /usr/include/eigen3
)

# ========================
# Link directories
# ========================
link_directories(${ORB_SLAM3_DIR}/lib)

# ========================
# Build executable
# ========================
add_executable(orbslam3_ros2_node
  src/orbslam3_ros2_node.cpp
)

ament_target_dependencies(orbslam3_ros2_node
  rclcpp
  sensor_msgs
  cv_bridge
)

target_link_libraries(orbslam3_ros2_node
  ${OpenCV_LIBS}
  ORB_SLAM3
  pango_display
  pango_windowing
  pango_opengl
  pango_core
  GL
  GLEW
  ${GLEW_LIBRARIES}
)
# ========================
# Install
# ========================
install(TARGETS
  orbslam3_ros2_node
  DESTINATION lib/${PROJECT_NAME}
)

# ========================
# ROS2 package export
# ========================
ament_package()
target_compile_options(orbslam3_ros2_node PRIVATE
  -fno-delete-null-pointer-checks
  -fno-strict-aliasing
)
