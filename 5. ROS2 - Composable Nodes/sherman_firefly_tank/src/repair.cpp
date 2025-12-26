#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>

namespace sherman_firefly_tank
{
class RepairNode : public rclcpp::Node
{
public:
  explicit RepairNode(const rclcpp::NodeOptions &options)
  : Node("repair_node", options)
  {
    // Declare a parameter for triggering repairs
    this->declare_parameter("repair_now", false);

    // Publisher to restore armor
    pub_ = this->create_publisher<std_msgs::msg::Float32>("armor", 10);

    // Timer checks periodically for a repair request
    timer_ = this->create_wall_timer(
      std::chrono::seconds(2),
      std::bind(&RepairNode::check_repair, this));

    RCLCPP_INFO(this->get_logger(), "RepairNode ready. Set 'repair_now' to true to repair the armor.");
  }

private:
  void check_repair()
  {
    bool repair = this->get_parameter("repair_now").as_bool();

    if (repair)
    {
      RCLCPP_INFO(this->get_logger(), "[Repair] Commencing armor repairs...");
      std_msgs::msg::Float32 msg;
      msg.data = 100.0f;  // Fully repaired armor
      pub_->publish(msg);

      // Log confirmation
      RCLCPP_INFO(this->get_logger(), "[Repair] Armor fully repaired to 100%% integrity.");

      // Reset flag
      this->set_parameter(rclcpp::Parameter("repair_now", false));
    }
  }

  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};
}  // namespace sherman_firefly_tank

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(sherman_firefly_tank::RepairNode)

