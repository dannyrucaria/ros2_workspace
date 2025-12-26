import rclpy
from rclpy.node import Node
from py_tuto_interfaces_akmal.msg import Name

class GreetingSubscriber(Node):
    def __init__(self):
        super().__init__('greeting_subscriber')
        self.subscription = self.create_subscription(
            Name, 'greeting_topic', self.listener_callback, 10)

    def listener_callback(self, msg):
        self.get_logger().info(f"Hello {msg.first_name}, message received!")

def main(args=None):
    rclpy.init(args=args)
    node = GreetingSubscriber()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()

