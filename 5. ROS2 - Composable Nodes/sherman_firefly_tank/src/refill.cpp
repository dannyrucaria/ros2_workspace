#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>

namespace sherman_firefly_tank
{
class RefillNode : public rclcpp::Node
{
public:
  explicit RefillNode(const rclcpp::NodeOptions &options)
  : Node("refill_node", options)
  {
    // Declare a "refill_now" parameter that the user can toggle
    this->declare_parameter("refill_now", false);

    // Publisher to reset fuel
    pub_ = this->create_publisher<std_msgs::msg::Float32>("fuel", 10);

    // Timer checks periodically if refill is requested
    timer_ = this->create_wall_timer(
      std::chrono::seconds(2),
      std::bind(&RefillNode::check_refill, this));

    RCLCPP_INFO(this->get_logger(), "RefillNode ready. Set 'refill_now' to true to refill the tank.");
  }

private:
  void check_refill()
  {
    bool refill = this->get_parameter("refill_now").as_bool();

    if (refill)
    {
      RCLCPP_INFO(this->get_logger(), "[Refill] Refueling tank...");
      std_msgs::msg::Float32 msg;
      msg.data = 100.0f;  // Restore to full
      pub_->publish(msg);

      // Log confirmation
      RCLCPP_INFO(this->get_logger(), "[Refill] Refueling complete! Tank is now full (100%%).");

      // Reset the flag so it doesn’t loop
      this->set_parameter(rclcpp::Parameter("refill_now", false));
    }
  }

  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};
}  // namespace sherman_firefly_tank

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(sherman_firefly_tank::RefillNode)

