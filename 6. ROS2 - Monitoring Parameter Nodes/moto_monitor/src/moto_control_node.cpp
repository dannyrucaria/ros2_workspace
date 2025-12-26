#include <chrono>
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "rcl_interfaces/msg/parameter_descriptor.hpp"

using namespace std::chrono_literals;

class MotoControlNode : public rclcpp::Node
{
public:
  MotoControlNode() : Node("moto_control_node")
  {
    // --- SLIDER PARAMETERS (with range descriptors for rqt) ---

    // SPEED SLIDER
    rcl_interfaces::msg::ParameterDescriptor speed_desc;
    speed_desc.description = "Current motorcycle speed in km/h";
    speed_desc.floating_point_range.resize(1);
    speed_desc.floating_point_range[0].from_value = 0.0;
    speed_desc.floating_point_range[0].to_value = 450.0;
    speed_desc.floating_point_range[0].step = 1.0;
    this->declare_parameter<double>("speed_kmh", 0.0, speed_desc);

    // BRAKE SLIDER
    rcl_interfaces::msg::ParameterDescriptor brake_desc;
    brake_desc.description = "Brake pressure percentage (0-100)";
    brake_desc.floating_point_range.resize(1);
    brake_desc.floating_point_range[0].from_value = 0.0;
    brake_desc.floating_point_range[0].to_value = 100.0;
    brake_desc.floating_point_range[0].step = 1.0;
    this->declare_parameter<double>("brake_pressure", 0.0, brake_desc);

    // LEAN ANGLE SLIDER
    rcl_interfaces::msg::ParameterDescriptor lean_desc;
    lean_desc.description = "Lean angle in degrees";
    lean_desc.floating_point_range.resize(1);
    lean_desc.floating_point_range[0].from_value = 0.0;
    lean_desc.floating_point_range[0].to_value = 70.0;
    lean_desc.floating_point_range[0].step = 0.5;
    this->declare_parameter<double>("lean_angle", 0.0, lean_desc);

    // --- INTERNAL PARAMETERS ---
    this->declare_parameter<double>("rpm", 1000.0);
    this->declare_parameter<int>("gear", 1);
    this->declare_parameter<std::string>("mode", "Eco");
    this->declare_parameter<double>("temp_engine", 80.0);

    last_speed_ = 0.0;

    // Timer for simulation
    timer_ = this->create_wall_timer(1000ms, std::bind(&MotoControlNode::simulate_telemetry, this));
    RCLCPP_INFO(this->get_logger(), "🏁 MotoControl Node ready — open rqt to control the bike!");
  }

void simulate_telemetry()
{
  // --- READ SLIDER INPUTS ---
  double input_speed = get_parameter("speed_kmh").as_double();
  double brake_pressure = get_parameter("brake_pressure").as_double();
  double lean_angle = get_parameter("lean_angle").as_double();

  // --- SMOOTH SPEED TRANSITION (no infinite loop) ---
  double speed_kmh = last_speed_;
  double diff = input_speed - speed_kmh;

  // Gradually move toward target if not too close
  if (std::fabs(diff) > 1.0)
    speed_kmh += diff * 0.3;  // 30% of difference each update
  else
    speed_kmh = input_speed;

  // Brake effect — stronger braking lowers speed faster
  if (brake_pressure > 0)
    speed_kmh -= brake_pressure / 10.0;

  speed_kmh = std::clamp(speed_kmh, 0.0, 420.0);
  last_speed_ = speed_kmh;

  // --- GEAR & MODE LOGIC ---
  int gear;
  std::string mode;
  if (speed_kmh <= 30) { gear = 1; mode = "Eco"; }
  else if (speed_kmh <= 60) { gear = 2; mode = "Eco"; }
  else if (speed_kmh <= 100) { gear = 3; mode = "Sport"; }
  else if (speed_kmh <= 160) { gear = 4; mode = "Sport"; }
  else if (speed_kmh <= 220) { gear = 5; mode = "Cruise"; }
  else { gear = 6; mode = "Cruise"; }

  // --- RPM CALC ---
  double rpm = 1000.0 + (speed_kmh * 40.0) + (gear * 200.0);
  rpm = std::min(rpm, 15000.0);

  // --- ENGINE TEMP ---
  double temp_engine = 80.0 + (speed_kmh / 5.0) + (gear * 1.2);
  temp_engine = std::min(temp_engine, 120.0);

  // --- CRASH CONDITIONS ---
  if (lean_angle > 55.0 && lean_angle < 60.0) {
    RCLCPP_WARN(this->get_logger(), "⚠️ Skidding detected! Lean angle dangerously high: %.1f°", lean_angle);
  } else if (lean_angle >= 60.0) {
    RCLCPP_FATAL(this->get_logger(), "💥 FATAL CRASH — Cause: Skidding (%.1f°).", lean_angle);
    rclcpp::shutdown();
    return;
  }

  if (speed_kmh > 400.0) {
    RCLCPP_FATAL(this->get_logger(), "🔥 FATAL CRASH — Cause: Overspeeding %.1f km/h, Engine exploded.", speed_kmh);
    rclcpp::shutdown();
    return;
  }

  if (brake_pressure > 80.0 && speed_kmh <= 1.0) {
    RCLCPP_ERROR(this->get_logger(), "🛑 Engine stalled — Cause: Heavy braking. Restart engine?");
    rclcpp::shutdown();
    return;
  }

  // --- UPDATE PARAMETERS ---
  this->set_parameter(rclcpp::Parameter("speed_kmh", speed_kmh));
  this->set_parameter(rclcpp::Parameter("rpm", rpm));
  this->set_parameter(rclcpp::Parameter("gear", gear));
  this->set_parameter(rclcpp::Parameter("mode", mode));
  this->set_parameter(rclcpp::Parameter("temp_engine", temp_engine));

  // --- EMOJIS ---
  std::string speed_emoji =
      (speed_kmh < 30) ? "🐢" :
      (speed_kmh < 100) ? "🏍️" :
      (speed_kmh < 200) ? "⚡" : "🚀";

  std::string brake_emoji =
      (brake_pressure < 20) ? "🟢" :
      (brake_pressure < 60) ? "🟡" : "🔴";

  std::string lean_emoji =
      (lean_angle < 20) ? "⬇️" :
      (lean_angle < 45) ? "↘️" : "⚠️";

  std::string temp_emoji =
      (temp_engine < 90) ? "❄️" :
      (temp_engine < 110) ? "🌡️" : "🔥";

  // --- TELEMETRY OUTPUT ---
  RCLCPP_INFO(
      this->get_logger(),
      "%s Speed: %.1f km/h | ⚙️ Gear: %d | 💨 RPM: %.0f | 🏁 Mode: %s | %s Lean: %.1f° | %s Temp: %.1f°C | 🦶 Brake: %.0f%% %s",
      speed_emoji.c_str(), speed_kmh, gear, rpm, mode.c_str(),
      lean_emoji.c_str(), lean_angle,
      temp_emoji.c_str(), temp_engine,
      brake_pressure, brake_emoji.c_str());
}

  double last_speed_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MotoControlNode>());
  rclcpp::shutdown();
  return 0;
}

