import rclpy
from rclpy.node import Node
from geometry_msgs.msg import TransformStamped
from tf2_ros import TransformBroadcaster
from tf_transformations import quaternion_from_euler
import math

class RobotTFBroadcaster2(Node):
    def __init__(self):
        super().__init__('robot_tf_broadcaster2')
        self.br = TransformBroadcaster(self)
        self.timer = self.create_timer(0.05, self.broadcast_tfs)
        self.t = 0.0

    def make_tf(self, parent, child, x, y, z, roll=0.0, pitch=0.0, yaw=0.0):
        t = TransformStamped()
        t.header.stamp = self.get_clock().now().to_msg()
        t.header.frame_id = parent
        t.child_frame_id = child
        t.transform.translation.x = float(x)
        t.transform.translation.y = float(y)
        t.transform.translation.z = float(z)

        qx, qy, qz, qw = quaternion_from_euler(roll, pitch, yaw)
        t.transform.rotation.x = qx
        t.transform.rotation.y = qy
        t.transform.rotation.z = qz
        t.transform.rotation.w = qw
        return t

    def broadcast_tfs(self):
        self.t += 0.05

        # ===== ORBIT AROUND WORLD FRAME =====
        R = 1.0          # orbit radius
        omega = 1.0      # orbit speed
        angle = omega * self.t

        # circular motion
        x = R * math.cos(angle)
        y = R * math.sin(angle)
        z = 0.3

        # robot should face inward
        yaw_inward = math.atan2(-y, -x)

        # ---- GLOBAL 90° RIGHT ROTATION ----
        global_offset = -math.pi / 2     # -90 degrees
        yaw = yaw_inward + global_offset

        # world -> base transform
        world_base = self.make_tf('world', 'base', x, y, z, yaw=yaw)

        # ===== ROBOT LINKS (STATIC RELATIVE TO BASE) =====
        base_body = self.make_tf('base', 'body', 0.0, 0.0, 0.0)
        body_r_arm = self.make_tf('body', 'r_arm', 0.2, -0.1, 0.0, yaw=-0.2)
        body_l_arm = self.make_tf('body', 'l_arm', -0.2, -0.1, 0.0, yaw=0.2)

        # cleaner mount
        body_cleaner_mount = self.make_tf('body', 'cleaner_mount', 0.0, 0.2, 0.0)

        # spinning cleaner
        cleaner_roll = (self.t * 6.0) % (2 * math.pi)
        cleaner = self.make_tf('cleaner_mount', 'cleaner', 0.0, 0.0, 0.0, roll=cleaner_roll)

        # leg
        body_e_leg = self.make_tf('body', 'e_leg', 0.0, 0.0, -0.2)

        # bobbing head
        head_yaw = 0.1 * math.sin(self.t)
        body_head = self.make_tf('body', 'head', 0.0, 0.0, 0.3, yaw=head_yaw)

        # spinning alarm
        alarm_yaw = (self.t * 4.0) % (2 * math.pi)
        head_alarm = self.make_tf('head', 'alarm', 0.0, 0.0, 0.1, yaw=alarm_yaw)

        transforms = [
            world_base,
            base_body,
            body_r_arm,
            body_l_arm,
            body_cleaner_mount,
            cleaner,
            body_e_leg,
            body_head,
            head_alarm
        ]

        for t in transforms:
            self.br.sendTransform(t)

def main():
    rclpy.init()
    node = RobotTFBroadcaster2()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        node.get_logger().info("Stopped cleanly by user.")
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()

