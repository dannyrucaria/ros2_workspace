#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>
#include <random>

namespace sherman_firefly_tank
{
class MovementSensor : public rclcpp::Node
{
public:
  explicit MovementSensor(const rclcpp::NodeOptions &options)
  : Node("movement_sensor", options)
  {
    // Declare parameter for speed (default 0 km/h)
    this->declare_parameter("speed", 0.0);
    fuel_level_ = 100.0f;  // assume full tank at start

    // Publisher for movement data
    pub_ = this->create_publisher<std_msgs::msg::Float32>("speed", 10);

    // Subscription to fuel sensor
    fuel_sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "fuel", 10,
      std::bind(&MovementSensor::on_fuel_update, this, std::placeholders::_1));

    // Timer updates every 3 seconds
    timer_ = this->create_wall_timer(
      std::chrono::seconds(3),
      std::bind(&MovementSensor::publish_speed_status, this));

    RCLCPP_INFO(this->get_logger(), "MovementSensor initialized (default speed 0 km/h)");
  }

private:
  void on_fuel_update(const std_msgs::msg::Float32::SharedPtr msg)
  {
    fuel_level_ = msg->data;
  }

  void publish_speed_status()
  {
    float speed_value = this->get_parameter("speed").as_double();

    if (fuel_level_ <= 0.0f)
    {
      // Tank cannot move
      speed_value = 0.0f;
      this->set_parameter(rclcpp::Parameter("speed", speed_value));

      std_msgs::msg::Float32 msg;
      msg.data = speed_value;
      pub_->publish(msg);

      RCLCPP_WARN(this->get_logger(), "⚠️ Engine offline — no fuel. Movement halted.");
      return;
    }

    // Randomly simulate movement and idle
    static std::default_random_engine generator(std::random_device{}());
    std::uniform_real_distribution<float> speed_change(0.0, 50.0); // up to 50 km/h
    std::uniform_int_distribution<int> chance(0, 1); // 50/50 chance of moving or idle

    if (chance(generator) == 1)
      speed_value = speed_change(generator);  // moving
    else
      speed_value = 0.0;  // idle

    // Update parameter and publish
    this->set_parameter(rclcpp::Parameter("speed", speed_value));

    std_msgs::msg::Float32 msg;
    msg.data = speed_value;
    pub_->publish(msg);

    // Display info
    if (speed_value == 0.0f)
      RCLCPP_INFO(this->get_logger(), "🚩 Movement: IDLE");
    else
      RCLCPP_INFO(this->get_logger(), "🏎️ Movement: %.1f km/h", speed_value);
  }

  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr pub_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr fuel_sub_;
  rclcpp::TimerBase::SharedPtr timer_;

  float fuel_level_;
};
}  // namespace sherman_firefly_tank

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(sherman_firefly_tank::MovementSensor)

