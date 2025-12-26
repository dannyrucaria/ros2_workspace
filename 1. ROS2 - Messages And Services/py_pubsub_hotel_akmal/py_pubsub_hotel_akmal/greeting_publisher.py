import rclpy
from rclpy.node import Node
from datetime import datetime
from py_tuto_interfaces_akmal.msg import Name

class GreetingPublisher(Node):
    def __init__(self):
        super().__init__('greeting_publisher')
        self.publisher_ = self.create_publisher(Name, 'greeting_topic', 10)
        timer_period = 2.0
        self.timer = self.create_timer(timer_period, self.timer_callback)

    def timer_callback(self):
        msg = Name()
        msg.first_name = "Akmal"
        now = datetime.now()
        response = f"Good day, Sir {msg.first_name}, Today's time is {now.strftime('%H:%M:%S')}, and the day is {now.strftime('%A')}."
        self.get_logger().info(response)
        self.publisher_.publish(msg)

def main(args=None):
    rclpy.init(args=args)
    node = GreetingPublisher()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()

