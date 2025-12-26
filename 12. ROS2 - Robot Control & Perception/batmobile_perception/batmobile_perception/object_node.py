#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image
from vision_msgs.msg import Detection2DArray, Detection2D, ObjectHypothesisWithPose
from vision_msgs.msg import BoundingBox2D, Pose2D
from std_msgs.msg import String
from cv_bridge import CvBridge
from visualization_msgs.msg import Marker, MarkerArray
import cv2
import torch
import numpy as np
import time

class YoloNode(Node):
    def __init__(self):
        super().__init__('yolo_node')

        # Subscriptions
        /bat_eyes/image_raw
        self.create_subscription(Image, "/bat_eyes/image_raw", self.image_callback, 10)
        #self.create_subscription(Image, "/image_raw", self.image_callback, 10)
        #self.create_subscription(Image, "/camera_sensor/image_raw", self.image_callback, 10) #

        # Publishers
        self.det_pub = self.create_publisher(Detection2DArray, "yolo_detections", 10)
        self.marker_pub = self.create_publisher(MarkerArray, "yolo_markers", 10)
        self.text_pub = self.create_publisher(String, "yolo_text", 10)
        self.image_pub = self.create_publisher(Image, "/yolo/annotated", 10)

        self.bridge = CvBridge()

        # Load YOLO model (v5s is small/lite, v8n is even lighter if ultralytics is installed)
        self.model = torch.hub.load("ultralytics/yolov5", "yolov5s", pretrained=True)
        self.model.conf = 0.4  # confidence threshold
        
        # Define classes to detect (street objects only)
        self.desired_classes = {
            0: 'person',           # 0
            2: 'car',              # 2
            3: 'motorcycle',       # 3
            5: 'bus',              # 5
            9: 'traffic light',    # 9
            11: 'stop sign'        # 11
        }
        
        self.get_logger().info("YOLOv5s model loaded.")
        self.get_logger().info(f"Detecting classes: {list(self.desired_classes.values())}")

    def image_callback(self, msg: Image):
        # Convert ROS image to OpenCV
        frame = self.bridge.imgmsg_to_cv2(msg, desired_encoding="bgr8")

        # Run inference
        results = self.model(frame)

        # Prepare detection message
        detections_msg = Detection2DArray()
        detections_msg.header = msg.header

        markers = MarkerArray()

        annotated_frame = frame.copy()

        marker_id = 0
        for i, det in enumerate(results.xyxy[0]):  # xyxy format
            x1, y1, x2, y2, conf, cls = det.tolist()
            cls_id = int(cls)
            
            # Filter to only desired classes
            if cls_id not in self.desired_classes:
                continue
            
            label = self.desired_classes[cls_id]
            score = float(conf)

            cv2.rectangle(
                annotated_frame,
                (int(x1), int(y1)),
                (int(x2), int(y2)),
                (0, 255, 0), 2
            )

            cv2.putText(
                annotated_frame,
                f"{label} ({score:.2f})",
                (int(x1), int(y1) - 10),
                cv2.FONT_HERSHEY_SIMPLEX,
                0.5,
                (0, 0, 255),
                2
            )

                    
            # Create Detection2D
            detection = Detection2D()
            detection.header = msg.header
            
            hypothesis = ObjectHypothesisWithPose()
            hypothesis.hypothesis.class_id = str(cls_id)
            hypothesis.hypothesis.score = float(conf)
            detection.results.append(hypothesis)

            bbox = BoundingBox2D()
            bbox.center = Pose2D()
            bbox.center.position.x = float((x1 + x2) / 2.0)
            bbox.center.position.y = float((y1 + y2) / 2.0)
            bbox.size_x = float(x2 - x1)
            bbox.size_y = float(y2 - y1)
            detection.bbox = bbox

            detections_msg.detections.append(detection)

            # RViz marker
            marker = Marker()
            marker.header = msg.header
            marker.ns = "yolo"
            marker.id = marker_id
            marker_id += 1
            marker.type = Marker.TEXT_VIEW_FACING
            marker.action = Marker.ADD
            marker.pose.orientation.w = 1.0
            marker.pose.position.x = 0.5  # fake depth (since 2D only)
            marker.pose.position.y = (x1 + x2) / 200.0
            marker.pose.position.z = (y1 + y2) / 200.0
            marker.scale.z = 0.2
            marker.color.r = 1.0
            marker.color.g = 1.0
            marker.color.b = 0.0
            marker.color.a = 1.0
            marker.text = f"{label} ({score:.2f})"
            markers.markers.append(marker)

        # Publish
        image_msg = self.bridge.cv2_to_imgmsg(annotated_frame, encoding="bgr8")
        image_msg.header = msg.header
        self.image_pub.publish(image_msg)
        self.det_pub.publish(detections_msg)
        self.marker_pub.publish(markers)


def main(args=None):
    rclpy.init(args=args)
    node = YoloNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == "__main__":
    main()
