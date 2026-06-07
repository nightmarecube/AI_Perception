#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>
#include <queue>
#include <mutex>
#include <thread>
#include <signal.h>
#include <csignal>
#include "System.h"

using std::placeholders::_1;

ORB_SLAM3::System* g_slam = nullptr;

void signalHandler(int sig) {
    if (g_slam) {
        g_slam->SaveKeyFrameTrajectoryTUM("KeyFrameTrajectory.txt");
        g_slam->Shutdown();
    }
    exit(0);
}

class ORBSLAM3Node : public rclcpp::Node
{
public:
    ORBSLAM3Node() : Node("orbslam3_ros2_node"), slam_(nullptr), initialized_(false)
    {
        RCLCPP_INFO(this->get_logger(), "ORB-SLAM3 ROS2 Node Started");

        auto img_qos = rclcpp::QoS(rclcpp::KeepLast(100))
            .reliability(rclcpp::ReliabilityPolicy::Reliable);
        auto imu_qos = rclcpp::QoS(rclcpp::KeepLast(1000))
            .reliability(rclcpp::ReliabilityPolicy::Reliable);

        image_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
            "/cam0/image_raw", img_qos,
            std::bind(&ORBSLAM3Node::imageCallback, this, _1));
        imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
            "/imu0", imu_qos,
            std::bind(&ORBSLAM3Node::imuCallback, this, _1));

        // Publish camera pose
        pose_pub_ = this->create_publisher<geometry_msgs::msg::PoseStamped>(
            "/slam/pose", 10);

        init_thread_ = std::thread([this]() {
            std::string vocab_file = "/home/nmcube/ORB_SLAM3/Vocabulary/ORBvoc.txt";
            std::string settings_file = "/home/nmcube/ORB_SLAM3/Examples/Monocular-Inertial/EuRoC.yaml";
            slam_ = new ORB_SLAM3::System(
                vocab_file, settings_file,
                ORB_SLAM3::System::IMU_MONOCULAR, false);
            g_slam = slam_;
            initialized_ = true;
            RCLCPP_INFO(this->get_logger(), "ORB-SLAM3 initialized and ready!");
        });
    }

    ~ORBSLAM3Node()
    {
        if (init_thread_.joinable()) init_thread_.join();
        if (slam_) {
            slam_->Shutdown();
            slam_->SaveKeyFrameTrajectoryTUM("KeyFrameTrajectory.txt");
            delete slam_;
        }
    }

private:
    void imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg)
    {
        std::lock_guard<std::mutex> lock(imu_mutex_);
        double t = msg->header.stamp.sec + msg->header.stamp.nanosec * 1e-9;
        imu_buf_.push(ORB_SLAM3::IMU::Point(
            msg->linear_acceleration.x,
            msg->linear_acceleration.y,
            msg->linear_acceleration.z,
            msg->angular_velocity.x,
            msg->angular_velocity.y,
            msg->angular_velocity.z,
            t));
    }

    void imageCallback(const sensor_msgs::msg::Image::SharedPtr msg)
    {
        if (!initialized_ || !slam_) return;
        try {
            cv_bridge::CvImagePtr cv_ptr =
                cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::MONO8);
            cv::Mat image_gray = cv_ptr->image;
            double timestamp = msg->header.stamp.sec +
                               msg->header.stamp.nanosec * 1e-9;

            std::vector<ORB_SLAM3::IMU::Point> imu_meas;
            {
                std::lock_guard<std::mutex> lock(imu_mutex_);
                while (!imu_buf_.empty()) {
                    imu_meas.push_back(imu_buf_.front());
                    imu_buf_.pop();
                }
            }

            Sophus::SE3f pose = slam_->TrackMonocular(image_gray, timestamp, imu_meas);
            int state = slam_->GetTrackingState();
            RCLCPP_INFO(this->get_logger(), "Tracking state: %d", state);

            // Publish pose when tracking
            if (state == 2) {
                auto pose_msg = geometry_msgs::msg::PoseStamped();
                pose_msg.header = msg->header;
                pose_msg.header.frame_id = "map";
                auto t = pose.translation();
                auto q = pose.unit_quaternion();
                pose_msg.pose.position.x = t.x();
                pose_msg.pose.position.y = t.y();
                pose_msg.pose.position.z = t.z();
                pose_msg.pose.orientation.x = q.x();
                pose_msg.pose.orientation.y = q.y();
                pose_msg.pose.orientation.z = q.z();
                pose_msg.pose.orientation.w = q.w();
                pose_pub_->publish(pose_msg);
            }
        } catch (const std::exception& e) {
            RCLCPP_ERROR(this->get_logger(), "Error: %s", e.what());
        }
    }

    ORB_SLAM3::System* slam_;
    std::atomic<bool> initialized_;
    std::thread init_thread_;
    std::mutex imu_mutex_;
    std::queue<ORB_SLAM3::IMU::Point> imu_buf_;
    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr image_sub_;
    rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr pose_pub_;
};

int main(int argc, char **argv)
{
    signal(SIGSEGV, signalHandler);
    signal(SIGABRT, signalHandler);
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ORBSLAM3Node>());
    rclcpp::shutdown();
    return 0;
}
