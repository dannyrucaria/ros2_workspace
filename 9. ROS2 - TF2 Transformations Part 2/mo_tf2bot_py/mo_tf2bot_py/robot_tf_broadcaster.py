import rclpy
from rclpy.node import Node
from geometry_msgs.msg import TransformStamped
from tf2_ros import TransformBroadcaster
from tf_transformations import quaternion_from_euler
import math

class RobotTFBroadcaster(Node):
    def __init__(self):
        super().__init__('robot_tf_broadcaster')
        self.br = TransformBroadcaster(self)
        self.timer = self.create_timer(0.05, self.broadcast_tfs)
        self.t = 0.0

    def make_tf(self, parent, child, x, y, z, roll=0.0, pitch=0.0, yaw=0.0):
        """Create and return a TransformStamped between parent and child frames."""
        t = TransformStamped()
        t.header.stamp = self.get_clock().now().to_msg()
        t.header.frame_id = parent
        t.child_frame_id = child
        t.transform.translation.x = float(x)
        t.transform.translation.y = float(y)
        t.transform.translation.z = float(z)

        # Convert Euler angles (radians) to quaternion
        qx, qy, qz, qw = quaternion_from_euler(roll, pitch, yaw)
        t.transform.rotation.x = qx
        t.transform.rotation.y = qy
        t.transform.rotation.z = qz
        t.transform.rotation.w = qw

        return t

    def shortest_angle_diff(self, target, current):
        """Compute the smallest difference between two angles (-pi to pi)."""
        diff = (target - current + math.pi) % (2 * math.pi) - math.pi
        return diff

    def broadcast_tfs(self):
        """Broadcast all robot part transforms with smooth corner rotations."""
        self.t += 0.05

        # --- Square path parameters ---
        side_length = 1.0
        speed = 1.0
        turn_time = 1.0
        period = side_length / speed
        total_segment = period + turn_time
        total_period = 4 * total_segment

        phase = self.t % total_period
        segment_index = int(phase // total_segment)
        phase_in_segment = phase % total_segment

        # Define start and end positions for each side
        sides = [
            ((0, 0), (side_length, 0)),        # +X
            ((side_length, 0), (side_length, side_length)),  # +Y
            ((side_length, side_length), (0, side_length)),  # -X
            ((0, side_length), (0, 0))         # -Y
        ]
        yaws = [0.0, math.pi/2, math.pi, -math.pi/2]

        start_pos, end_pos = sides[segment_index]
        start_yaw = yaws[segment_index]
        end_yaw = yaws[(segment_index + 1) % 4]

        if phase_in_segment < period:
            # Moving along side
            ratio = phase_in_segment / period
            x = start_pos[0] + (end_pos[0] - start_pos[0]) * ratio
            y = start_pos[1] + (end_pos[1] - start_pos[1]) * ratio
            base_yaw = start_yaw
        else:
            # Rotating at corner smoothly
            x = end_pos[0]
            y = end_pos[1]
            ratio = (phase_in_segment - period) / turn_time
            angle_diff = self.shortest_angle_diff(end_yaw, start_yaw)
            base_yaw = start_yaw + angle_diff * ratio

        # world -> base
        world_base = self.make_tf('world', 'base', x, y, 0.3, yaw=base_yaw)

        # --- Everything else relative to base ---
        base_body = self.make_tf('base', 'body', 0.0, 0.0, 0.0)
        body_r_arm = self.make_tf('body', 'r_arm', 0.2, -0.1, 0.0, yaw=-0.2)
        body_l_arm = self.make_tf('body', 'l_arm', -0.2, -0.1, 0.0, yaw=0.2)
        body_cleaner_mount = self.make_tf('body', 'cleaner_mount', 0.0, 0.2, 0.0)

        # Cleaner horizontal spin
        cleaner_roll = (self.t * 6.0) % (2 * math.pi)
        cleaner = self.make_tf('cleaner_mount', 'cleaner', 0.0, 0.0, 0.0, roll=cleaner_roll)

        # Legs
        body_e_leg = self.make_tf('body', 'e_leg', 0.0, 0.0, -0.2)

        # Head bobbing
        head_yaw = 0.1 * math.sin(self.t)
        body_head = self.make_tf('body', 'head', 0.0, 0.0, 0.3, yaw=head_yaw)

        # Alarm spin
        alarm_yaw = (self.t * 4.0) % (2 * math.pi)
        head_alarm = self.make_tf('head', 'alarm', 0.0, 0.0, 0.1, yaw=alarm_yaw)

        # Broadcast all transforms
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
    node = RobotTFBroadcaster()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        node.get_logger().info('Node stopped cleanly by user.')
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()

