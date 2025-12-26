import rclpy
from rclpy.node import Node
from tf2_ros import Buffer, TransformListener, TransformException
import math

class RobotTFListener2(Node):
    def __init__(self):
        super().__init__('robot_tf_listener2')
        self.tf_buffer = Buffer()
        self.tf_listener = TransformListener(self.tf_buffer, self)
        self.timer = self.create_timer(0.1, self.on_timer)
        self.get_logger().info("Listener2 started...")

    def on_timer(self):
        from_frame = 'base'
        to_frame = 'cleaner'

        try:
            now = rclpy.time.Time()
            trans = self.tf_buffer.lookup_transform(from_frame, to_frame, now)

            x = trans.transform.translation.x
            y = trans.transform.translation.y
            z = trans.transform.translation.z

            q = trans.transform.rotation
            dist = math.sqrt(x*x + y*y + z*z)

            self.get_logger().info(
                f"[{from_frame}->{to_frame}] pos=({x:.2f},{y:.2f},{z:.2f}) "
                f"dist={dist:.3f} quat=({q.x:.2f},{q.y:.2f},{q.z:.2f},{q.w:.2f})"
            )

        except TransformException as ex:
            self.get_logger().warn(f"TF error: {ex}")


def main():
    rclpy.init()
    node = RobotTFListener2()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        node.get_logger().info("Stopped cleanly")
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()

