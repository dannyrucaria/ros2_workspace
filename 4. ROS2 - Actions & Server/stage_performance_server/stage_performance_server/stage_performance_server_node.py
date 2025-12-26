import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer, CancelResponse, GoalResponse
from stage_performance_interfaces.action import StagePerformance
import time
import sys
import signal


class StagePerformanceServer(Node):

    def __init__(self):
        super().__init__('stage_performance_server')
        self._action_server = ActionServer(
            self,
            StagePerformance,
            'stage_performance',
            execute_callback=self.execute_callback,
            goal_callback=self.goal_callback,
            cancel_callback=self.cancel_callback
        )
        self.get_logger().info('🎤 Stage Performance Server is ready!')

    def goal_callback(self, goal_request):
        self.get_logger().info('Received new performance request.')
        return GoalResponse.ACCEPT

    def cancel_callback(self, goal_handle):
        self.get_logger().warn('Performance has been cancelled by user.')
        return CancelResponse.ACCEPT

    async def execute_callback(self, goal_handle):
        self.get_logger().info('Starting stage performance sequence...')
        performers = goal_handle.request.performer_list
        feedback_msg = StagePerformance.Feedback()

        # Handle empty performer list
        if not performers:
            feedback_msg.current_status = "No performers in the list! That's all folks!"
            goal_handle.publish_feedback(feedback_msg)
            result = StagePerformance.Result()
            result.final_message = "Empty performer list. Show cancelled!"
            goal_handle.succeed()
            return result

        for i, performer in enumerate(performers, 1):
            # Cancel check
            if goal_handle.is_cancel_requested:
                goal_handle.canceled()
                result = StagePerformance.Result()
                result.final_message = f"Performance cancelled at performer {performer}."
                self.get_logger().warn(result.final_message)
                return result

            feedback_msg.current_status = f"🎭 Calling performer {i}/{len(performers)}: {performer}"
            self.get_logger().info(feedback_msg.current_status)
            goal_handle.publish_feedback(feedback_msg)
            self._sleep_with_cancel(goal_handle, 2)

            feedback_msg.current_status = f"✨ {performer} is now performing on stage..."
            self.get_logger().info(feedback_msg.current_status)
            goal_handle.publish_feedback(feedback_msg)
            self._sleep_with_cancel(goal_handle, 3)

            feedback_msg.current_status = f"👏 {performer} has finished their performance!"
            self.get_logger().info(feedback_msg.current_status)
            goal_handle.publish_feedback(feedback_msg)
            self._sleep_with_cancel(goal_handle, 1)

        result = StagePerformance.Result()
        result.final_message = "🎉 All performers have completed their acts! That’s all folks!"
        goal_handle.succeed()
        self.get_logger().info(result.final_message)
        return result

    def _sleep_with_cancel(self, goal_handle, duration):
        """Sleep in small chunks to allow cancel checking."""
        for _ in range(int(duration * 10)):  # check every 0.1s
            if goal_handle.is_cancel_requested:
                goal_handle.canceled()
                raise Exception("Cancelled during sleep.")
            time.sleep(0.1)


def main(args=None):
    rclpy.init(args=args)
    node = StagePerformanceServer()

    # Define graceful shutdown *before* using it
    def graceful_shutdown(sig, frame):
        node.get_logger().info("Server shutting down gracefully...")
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()
        sys.exit(0)

    # Catch Ctrl+C and SIGTERM
    signal.signal(signal.SIGINT, graceful_shutdown)
    signal.signal(signal.SIGTERM, graceful_shutdown)

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        graceful_shutdown(None, None)


if __name__ == '__main__':
    main()

