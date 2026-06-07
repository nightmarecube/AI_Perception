#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image
from geometry_msgs.msg import PoseStamped
from cv_bridge import CvBridge
import cv2
import sys
import json
sys.path.insert(0, '/home/nmcube/yolov8_env/lib/python3.10/site-packages')
from ultralytics import YOLO

class YOLODetectorNode(Node):
    def __init__(self):
        super().__init__('yolo_detector_node')
        self.bridge = CvBridge()
        self.model = YOLO('/home/nmcube/runs/detect/fallen_person_detector/weights/best.pt')
        self.current_pose = None
        self.victim_locations = []

        self.sub = self.create_subscription(
            Image, '/cam0/image_raw', self.image_callback, 10)
        self.pose_sub = self.create_subscription(
            PoseStamped, '/slam/pose', self.pose_callback, 10)
        self.pub = self.create_publisher(Image, '/detections/image', 10)
        self.get_logger().info('YOLO Detector ready!')

    def pose_callback(self, msg):
        self.current_pose = msg.pose

    def image_callback(self, msg):
        cv_image = self.bridge.imgmsg_to_cv2(msg, 'mono8')
        cv_bgr = cv2.cvtColor(cv_image, cv2.COLOR_GRAY2BGR)
        results = self.model(cv_bgr, conf=0.85, verbose=False)
        annotated = results[0].plot()

        for box in results[0].boxes:
            cls = int(box.cls)
            conf = float(box.conf)
            name = self.model.names[cls]

            if name == 'Lying_Person' and self.current_pose is not None:
                x = self.current_pose.position.x
                y = self.current_pose.position.y
                z = self.current_pose.position.z
                self.victim_locations.append({'x': x, 'y': y, 'z': z, 'conf': conf})
                self.get_logger().info(
                    f'VICTIM FOUND at map position: x={x:.3f}, y={y:.3f}, z={z:.3f} (conf={conf:.2f})')

                # Save detection image
                img_path = f'/home/nmcube/detection_{conf:.2f}_{len(self.victim_locations)}.jpg'
                cv2.imwrite(img_path, annotated)
                self.get_logger().info(f'Saved detection image: {img_path}')

                with open('/home/nmcube/victim_locations.json', 'w') as f:
                    json.dump(self.victim_locations, f, indent=2)

        out_msg = self.bridge.cv2_to_imgmsg(annotated, 'bgr8')
        self.pub.publish(out_msg)

def main():
    rclpy.init()
    node = YOLODetectorNode()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main()
