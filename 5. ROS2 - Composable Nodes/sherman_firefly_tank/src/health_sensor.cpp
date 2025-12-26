#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>

namespace sherman_firefly_tank
{
class HealthSensor : public rclcpp::Node
{
public:
  explicit HealthSensor(const rclcpp::NodeOptions &options)
  : Node("health_sensor", options)
  {
    pub_ = this->create_publisher<std_msgs::msg::Float32>("health", 10);

    // Subscribe to armor and fuel topics
    armor_sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "armor", 10,
      [this](std_msgs::msg::Float32::SharedPtr msg) {
        armor_ = msg->data;
        compute_health();
      });

    fuel_sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "fuel", 10,
      [this](std_msgs::msg::Float32::SharedPtr msg) {
        fuel_ = msg->data;
        compute_health();
      });

    RCLCPP_INFO(this->get_logger(), "🩺 HealthSensor initialized. Monitoring armor & fuel...");
  }

private:
  void compute_health()
  {
    // Compute the average health based on armor and fuel
    float health_value = (armor_ + fuel_) / 2.0f;

    // Publish the computed health value
    std_msgs::msg::Float32 msg;
    msg.data = health_value;
    pub_->publish(msg);

    // Check critical states
    if (armor_ <= 0.0f && fuel_ <= 0.0f)
    {
      RCLCPP_FATAL(this->get_logger(),
        "💥 CRITICAL FAILURE: Armor and Fuel depleted! Explosion imminent!");
      RCLCPP_FATAL(this->get_logger(),
        "💀 The Sherman Firefly has been destroyed. Shutting down systems...");
      rclcpp::shutdown();  // Ends the simulation
      return;
    }
    else if (health_value <= 25.0f)
    {
      RCLCPP_WARN(this->get_logger(),
        "⚠️ Health critical! Systems failing (%.1f%%)", health_value);
    }
    else
    {
      RCLCPP_INFO(this->get_logger(), "❤️ Overall Tank Health: %.1f%%", health_value);
    }
  }

  // Subscribers
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr armor_sub_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr fuel_sub_;

  // Publisher
  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr pub_;

  // Stored data
  float armor_{100.0f};
  float fuel_{100.0f};
};
}  // namespace sherman_firefly_tank

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(sherman_firefly_tank::HealthSensor)

