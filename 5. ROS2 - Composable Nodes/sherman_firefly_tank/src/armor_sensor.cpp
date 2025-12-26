#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>
#include <random>

namespace sherman_firefly_tank
{
class ArmorSensor : public rclcpp::Node
{
public:
  explicit ArmorSensor(const rclcpp::NodeOptions &options)
  : Node("armor_sensor", options)
  {
    // Declare armor integrity parameter (default 100%)
    this->declare_parameter("armor", 100.0);

    pub_ = this->create_publisher<std_msgs::msg::Float32>("armor", 10);

    // Timer updates every 2 seconds
    timer_ = this->create_wall_timer(
      std::chrono::seconds(2),
      std::bind(&ArmorSensor::publish_armor_status, this));

    RCLCPP_INFO(this->get_logger(), "ArmorSensor initialized (default armor 100%%)");
  }

private:
  void publish_armor_status()
  {
    float armor_value = this->get_parameter("armor").as_double();

    // Simulate light wear: random drop between 0–1.5% occasionally
    static std::default_random_engine generator(std::random_device{}());
    std::uniform_real_distribution<float> damage(0.0, 1.5);

    armor_value -= damage(generator);
    if (armor_value < 0.0f)
      armor_value = 0.0f;

    // Update parameter
    this->set_parameter(rclcpp::Parameter("armor", armor_value));

    // Publish armor value
    std_msgs::msg::Float32 msg;
    msg.data = armor_value;
    pub_->publish(msg);

    // Display armor status
    if (armor_value == 0.0f)
    {
      RCLCPP_ERROR(this->get_logger(),
        "💥 Armor integrity: 0%% — SYSTEM BREACH DETECTED! Hull critically compromised!");
    }
    else if (armor_value < 30.0f)
    {
      RCLCPP_WARN(this->get_logger(),
        "⚠️ Armor is heavily damaged (%.1f%%). Return to base immediately!", armor_value);
    }
    else
    {
      RCLCPP_INFO(this->get_logger(), "🛡️ Armor integrity: %.1f%%", armor_value);
    }
  }

  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};
}  // namespace sherman_firefly_tank

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(sherman_firefly_tank::ArmorSensor)

