import sys
import rclpy
from rclpy.node import Node
from py_tuto_interfaces_akmal.srv import HotelService

class HotelServiceClient(Node):
    def __init__(self):
        super().__init__('hotel_service_client')
        self.client = self.create_client(HotelService, 'hotel_service')
        while not self.client.wait_for_service(timeout_sec=1.0):
            self.get_logger().info('Waiting for hotel_service...')

    def send_request(self, main_option, sub_option):
        req = HotelService.Request()
        req.main_option = main_option
        req.sub_option = sub_option
        return self.client.call_async(req)

def main(args=None):
    rclpy.init(args=args)
    node = HotelServiceClient()

    if len(sys.argv) < 3:
        print("Usage: ros2 run py_pubsub_hotel_akmal hotel_service_client <main_option> <sub_option>")
        return

    main_option = int(sys.argv[1])
    sub_option = int(sys.argv[2])

    future = node.send_request(main_option, sub_option)
    rclpy.spin_until_future_complete(node, future)

    if future.result() is not None:
        print(f"Response: {future.result().response}")
    else:
        print("Service call failed")

    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()

