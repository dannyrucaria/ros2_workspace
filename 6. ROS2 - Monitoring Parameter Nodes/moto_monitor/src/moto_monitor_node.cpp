#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"

class MotoMonitorNode : public rclcpp::Node
{
public:
  MotoMonitorNode() : Node("moto_monitor_node")
  {
    RCLCPP_INFO(this->get_logger(), "🧭 MotoMonitor Node started — listening for motorcycle telemetry...");

    param_subscriber_ = std::make_shared<rclcpp::ParameterEventHandler>(this);

    add_callback("speed_kmh");
    add_callback("rpm");
    add_callback("gear");
    add_callback("mode");
    add_callback("lean_angle");
    add_callback("temp_engine");
  }

private:
  void add_callback(const std::string &param_name)
  {
    auto cb = [this](const rclcpp::Parameter &p) {
      std::string name = p.get_name();

      // --- SPEED ---
      if (name == "speed_kmh") {
        double v = p.as_double();
        std::string emoji =
            (v < 30) ? "🐢" :
            (v < 100) ? "🏍️" :
            (v < 200) ? "⚡" : "🚀";

        RCLCPP_INFO(this->get_logger(), "%s Speed updated: %.1f km/h", emoji.c_str(), v);

        if (v > 330.0)
          RCLCPP_WARN(this->get_logger(), "🚨 Overspeed warning! %.1f km/h", v);
      }

      // --- RPM ---
      else if (name == "rpm") {
        double rpm = p.as_double();
        std::string emoji =
            (rpm < 4000) ? "💤" :
            (rpm < 8000) ? "💨" :
            (rpm < 12000) ? "⚙️" : "🔥";
        RCLCPP_INFO(this->get_logger(), "%s RPM: %.0f", emoji.c_str(), rpm);
      }

      // --- GEAR ---
      else if (name == "gear") {
        int gear = p.as_int();
        std::string emoji =
            (gear == 0) ? "⚪️" :
            (gear == 1) ? "⚙️" :
            (gear == 2) ? "⚙️⚙️" :
            (gear == 3) ? "⚙️⚙️⚙️" :
            (gear == 4) ? "🏁" :
            (gear == 5) ? "🛞" : "🚀";
        RCLCPP_INFO(this->get_logger(), "%s Gear: %d", emoji.c_str(), gear);
      }

      // --- MODE ---
      else if (name == "mode") {
        std::string mode = p.as_string();
        std::string emoji =
            (mode == "Eco") ? "🌱" :
            (mode == "Sport") ? "🔥" : "🌈";
        RCLCPP_INFO(this->get_logger(), "%s Mode changed to: %s", emoji.c_str(), mode.c_str());
      }

      // --- LEAN ANGLE ---
      else if (name == "lean_angle") {
        double lean = p.as_double();
        std::string emoji =
            (lean < 15) ? "⬇️" :
            (lean < 35) ? "↘️" :
            (lean < 55) ? "⚠️" : "💥";
        RCLCPP_INFO(this->get_logger(), "%s Lean angle: %.1f°", emoji.c_str(), lean);

        if (lean > 60.0)
          RCLCPP_WARN(this->get_logger(), "🚧 Extreme lean angle! (%.1f°)", lean);
      }

      // --- ENGINE TEMP ---
      else if (name == "temp_engine") {
        double t = p.as_double();
        std::string emoji =
            (t < 90) ? "❄️" :
            (t < 110) ? "🌡️" : "🔥";
        RCLCPP_INFO(this->get_logger(), "%s Engine Temp: %.1f°C", emoji.c_str(), t);

        if (t > 110.0)
          RCLCPP_WARN(this->get_logger(), "🔥 Engine overheating! (%.1f°C)", t);
      }
    };

    cb_handles_.push_back(param_subscriber_->add_parameter_callback(param_name, cb, "moto_control_node"));
  }

  std::shared_ptr<rclcpp::ParameterEventHandler> param_subscriber_;
  std::vector<std::shared_ptr<rclcpp::ParameterCallbackHandle>> cb_handles_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MotoMonitorNode>());
  rclcpp::shutdown();
  return 0;
}

