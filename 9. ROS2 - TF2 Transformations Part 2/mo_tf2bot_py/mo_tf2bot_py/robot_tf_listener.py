import rclpy
from rclpy.node import Node
from tf2_ros import Buffer, TransformListener, TransformException
from tf_transformations import quaternion_from_euler
import math

class RobotTFListener(Node):
    def __init__(self):
        super().__init__('robot_tf_listener')

        # TF2 buffer + listener setup
        self.tf_buffer = Buffer()
        self.tf_listener = TransformListener(self.tf_buffer, self)

        # Timer to repeatedly check transform
        self.timer = self.create_timer(0.1, self.on_timer)
        self.get_logger().info("TF2 Listener node started. Listening for transforms...")

    def on_timer(self):
        try:
            # You can change these frames as you like
            from_frame = 'base'
            to_frame = 'cleaner'

            # Lookup transform
            now = rclpy.time.Time()
            trans = self.tf_buffer.lookup_transform(
                from_frame,  # target frame
                to_frame,    # source frame
                now
            )

            # Extract translation
            x = trans.transform.translation.x
            y = trans.transform.translation.y
            z = trans.transform.translation.z

            # Extract rotation quaternion
            qx = trans.transform.rotation.x
            qy = trans.transform.rotation.y
            qz = trans.transform.rotation.z
            qw = trans.transform.rotation.w

            # Compute simple distance from base
            dist = math.sqrt(x**2 + y**2 + z**2)

            self.get_logger().info(
                f"[{from_frame} → {to_frame}] "
                f"Position: (x={x:.2f}, y={y:.2f}, z={z:.2f}), "
                f"Distance: {dist:.3f}, "
                f"Quat: ({qx:.2f}, {qy:.2f}, {qz:.2f}, {qw:.2f})"
            )

        except TransformException as ex:
            self.get_logger().warn(f"Could not transform {from_frame} → {to_frame}: {ex}")


def main():
    rclpy.init()
    node = RobotTFListener()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        node.get_logger().info("TF2 Listener node stopped cleanly by user.")
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()

