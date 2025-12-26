#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>

namespace sherman_firefly_tank
{
class FuelSensor : public rclcpp::Node
{
public:
  explicit FuelSensor(const rclcpp::NodeOptions &options)
  : Node("fuel_sensor", options)
  {
    // Declare initial fuel level (default 100%)
    this->declare_parameter("fuel", 100.0);

    pub_ = this->create_publisher<std_msgs::msg::Float32>("fuel", 10);

    // Timer triggers every 2 seconds (fuel drain)
    timer_ = this->create_wall_timer(
      std::chrono::seconds(2),
      std::bind(&FuelSensor::publish_fuel_status, this));

    RCLCPP_INFO(this->get_logger(), "FuelSensor initialized (default fuel 100%%)");
  }

private:
  void publish_fuel_status()
  {
    float fuel_value = this->get_parameter("fuel").as_double();

    // Decrease fuel by 1 per tick
    fuel_value -= 1.0f;
    if (fuel_value < 0.0f)
      fuel_value = 0.0f;

    // Update parameter
    this->set_parameter(rclcpp::Parameter("fuel", fuel_value));

    // Publish updated value
    std_msgs::msg::Float32 msg;
    msg.data = fuel_value;
    pub_->publish(msg);

    // Display status messages
    if (fuel_value <= 0.0f)
    {
      RCLCPP_FATAL(this->get_logger(), "⛽️❗ Fuel depleted! Engine shutting down this node...");
      timer_->cancel();
      RCLCPP_INFO(this->get_logger(), "FuelSensor node has stopped. Awaiting refill command.");
      return;
    }
    else if (fuel_value <= 20.0f)
    {
      RCLCPP_WARN(this->get_logger(), "⛽️⚠️ Warning: Low fuel level (%.1f%% remaining)", fuel_value);
    }
    else
    {
      RCLCPP_INFO(this->get_logger(), "⛽️ Fuel: %.1f%%", fuel_value);
    }
  }

  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};
}  // namespace sherman_firefly_tank

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(sherman_firefly_tank::FuelSensor)

