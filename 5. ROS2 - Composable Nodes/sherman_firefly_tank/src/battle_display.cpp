#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>
#include <sstream>

namespace sherman_firefly_tank
{
class BattleDisplay : public rclcpp::Node
{
public:
  explicit BattleDisplay(const rclcpp::NodeOptions & options)
  : Node("battle_display", options)
  {
    // Declare parameters for which sensors to show
    this->declare_parameter("show_armor", true);
    this->declare_parameter("show_fuel", true);
    this->declare_parameter("show_speed", true);
    this->declare_parameter("show_health", true);

    show_armor_ = this->get_parameter("show_armor").as_bool();
    show_fuel_ = this->get_parameter("show_fuel").as_bool();
    show_speed_ = this->get_parameter("show_speed").as_bool();
    show_health_ = this->get_parameter("show_health").as_bool();

    // Parameter callback (so user can toggle visibility)
    param_callback_handle_ = this->add_on_set_parameters_callback(
      std::bind(&BattleDisplay::on_param_change, this, std::placeholders::_1));

    // Subscriptions
    armor_sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "armor", 10,
      [this](std_msgs::msg::Float32::SharedPtr msg) {
        armor_ = msg->data;
        show_status();
      });

    fuel_sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "fuel", 10,
      [this](std_msgs::msg::Float32::SharedPtr msg) {
        fuel_ = msg->data;
        show_status();
      });

    speed_sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "speed", 10,
      [this](std_msgs::msg::Float32::SharedPtr msg) {
        speed_ = msg->data;
        show_status();
      });

    health_sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "health", 10,
      [this](std_msgs::msg::Float32::SharedPtr msg) {
        health_ = msg->data;
        show_status();
      });

    RCLCPP_INFO(this->get_logger(), "⚔️ BattleDisplay initialized. Monitoring tank status...");
  }

private:
  // Handle parameter changes dynamically
  rcl_interfaces::msg::SetParametersResult on_param_change(
    const std::vector<rclcpp::Parameter> & params)
  {
    for (const auto & param : params) {
      if (param.get_name() == "show_armor") show_armor_ = param.as_bool();
      else if (param.get_name() == "show_fuel") show_fuel_ = param.as_bool();
      else if (param.get_name() == "show_speed") show_speed_ = param.as_bool();
      else if (param.get_name() == "show_health") show_health_ = param.as_bool();
    }

    rcl_interfaces::msg::SetParametersResult result;
    result.successful = true;
    return result;
  }

  // Display combined tank status
  void show_status()
  {
    std::stringstream ss;
    ss << "[Sherman Firefly] ";

    bool any_data = false;

    if (show_armor_ && this->count_publishers("armor") > 0) {
      ss << "🛡️ Armor: " << armor_ << "% ";
      any_data = true;
    }

    if (show_fuel_ && this->count_publishers("fuel") > 0) {
      ss << "⛽ Fuel: " << fuel_ << "% ";
      any_data = true;
    }

    if (show_speed_ && this->count_publishers("speed") > 0) {
      ss << "🏎️ Speed: " << speed_ << " km/h ";
      any_data = true;
    }

    if (show_health_ && this->count_publishers("health") > 0) {
      ss << "❤️ Health: " << health_ << "%";
      any_data = true;
    }

    if (any_data)
      RCLCPP_INFO(get_logger(), "%s", ss.str().c_str());
    else
      RCLCPP_INFO(get_logger(), "[Sherman Firefly] No active sensors detected.");
  }

  // Subscriptions
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr armor_sub_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr fuel_sub_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr speed_sub_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr health_sub_;

  // Parameters
  bool show_armor_;
  bool show_fuel_;
  bool show_speed_;
  bool show_health_;
  OnSetParametersCallbackHandle::SharedPtr param_callback_handle_;

  // Stored data
  float armor_{0.0f};
  float fuel_{0.0f};
  float speed_{0.0f};
  float health_{0.0f};
};
}  // namespace sherman_firefly_tank

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(sherman_firefly_tank::BattleDisplay)

