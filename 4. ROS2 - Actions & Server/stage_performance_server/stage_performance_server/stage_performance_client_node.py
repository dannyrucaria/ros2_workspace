import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from stage_performance_interfaces.action import StagePerformance
import sys
import signal


class StagePerformanceClient(Node):
    def __init__(self):
        super().__init__('stage_performance_client')
        self._action_client = ActionClient(self, StagePerformance, 'stage_performance')
        self.goal_handle = None
        self.get_logger().info('🎬 Stage Performance Client is ready!')

    def send_goal(self, performers):
        goal_msg = StagePerformance.Goal()
        goal_msg.performer_list = performers

        self.get_logger().info(f'Sending performer list: {performers}')
        self._action_client.wait_for_server()

        self._send_goal_future = self._action_client.send_goal_async(
            goal_msg, feedback_callback=self.feedback_callback
        )
        self._send_goal_future.add_done_callback(self.goal_response_callback)

    def feedback_callback(self, feedback_msg):
        self.get_logger().info(f'🎧 Feedback: {feedback_msg.feedback.current_status}')

    def goal_response_callback(self, future):
        goal_handle = future.result()
        if not goal_handle.accepted:
            self.get_logger().warn('🚫 Performance request was rejected!')
            return

        self.get_logger().info('✅ Performance request accepted! Starting show...')
        self.goal_handle = goal_handle
        self._get_result_future = goal_handle.get_result_async()
        self._get_result_future.add_done_callback(self.get_result_callback)

    def get_result_callback(self, future):
        result = future.result().result
        self.get_logger().info(f'🏁 Final Message: {result.final_message}')

    def cancel_show(self):
        """Cancel the ongoing performance."""
        if self.goal_handle:
            self.get_logger().warn('🛑 Cancelling performance...')
            cancel_future = self.goal_handle.cancel_goal_async()
            rclpy.spin_until_future_complete(self, cancel_future)
            self.get_logger().info('❌ Performance cancelled successfully!')
        else:
            self.get_logger().warn("No active performance to cancel.")


def main(args=None):
    rclpy.init(args=args)
    client = StagePerformanceClient()

    # Define graceful shutdown before registering signals
    def graceful_shutdown(sig, frame):
        client.get_logger().info("Client shutting down gracefully...")
        client.cancel_show()
        client.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()
        sys.exit(0)

    # Catch Ctrl+C and SIGTERM
    signal.signal(signal.SIGINT, graceful_shutdown)
    signal.signal(signal.SIGTERM, graceful_shutdown)

    # User input
    names = input("Enter performer names separated by commas: ").split(',')
    names = [n.strip() for n in names if n.strip()]

    client.send_goal(names)

    try:
        rclpy.spin(client)
    except KeyboardInterrupt:
        graceful_shutdown(None, None)


if __name__ == '__main__':
    main()

