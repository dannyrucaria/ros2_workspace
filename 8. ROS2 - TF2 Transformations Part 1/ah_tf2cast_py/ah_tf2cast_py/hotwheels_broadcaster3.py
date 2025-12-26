#!/usr/bin/env python3
import math
import sys
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import TransformStamped
from tf2_ros.static_transform_broadcaster import StaticTransformBroadcaster


def quaternion_from_euler(roll, pitch, yaw):
    roll = math.radians(float(roll))
    pitch = math.radians(float(pitch))
    yaw = math.radians(float(yaw))
    cy = math.cos(yaw * 0.5)
    sy = math.sin(yaw * 0.5)
    cp = math.cos(pitch * 0.5)
    sp = math.sin(pitch * 0.5)
    cr = math.cos(roll * 0.5)
    sr = math.sin(roll * 0.5)
    qw = cr * cp * cy + sr * sp * sy
    qx = sr * cp * cy - cr * sp * sy
    qy = cr * sp * cy + sr * cp * sy
    qz = cr * cp * sy - sr * sp * cy
    return qx, qy, qz, qw


class HotWheelsBroadcaster3(Node):
    def __init__(self, args):
        super().__init__('hotwheels_broadcaster3')
        self.broadcaster = StaticTransformBroadcaster(self)

        if len(args) < 7:
            self.get_logger().error("Usage: <child_frame> <x> <y> <z> <roll> <pitch> <yaw>")
            return

        child_frame, x, y, z, roll, pitch, yaw = args[1:8]

        t = TransformStamped()
        t.header.stamp = self.get_clock().now().to_msg()
        t.header.frame_id = 'hotwheel2'
        t.child_frame_id = child_frame
        t.transform.translation.x = float(x)
        t.transform.translation.y = float(y)
        t.transform.translation.z = float(z)

        qx, qy, qz, qw = quaternion_from_euler(roll, pitch, yaw)
        t.transform.rotation.x = qx
        t.transform.rotation.y = qy
        t.transform.rotation.z = qz
        t.transform.rotation.w = qw

        self.broadcaster.sendTransform(t)
        self.get_logger().info(
            f'🚑 Transform for {child_frame} published at '
            f'x:{x}, y:{y}, z:{z}, roll:{roll}, pitch:{pitch}, yaw:{yaw}'
        )


def main(args=None):
    rclpy.init(args=args)
    node = HotWheelsBroadcaster3(sys.argv)
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
