#include "rclcpp/rclcpp.hpp"
#include "rcl_interfaces/msg/parameter_descriptor.hpp"

class CarSpeedNode : public rclcpp::Node
{
public:
    CarSpeedNode()
    : Node("car_speed_node"), speed_(0.0)
    {
        // Range for acceleration/brake
        rcl_interfaces::msg::FloatingPointRange range;
        range.from_value = 0.0;
        range.to_value = 300.0;
        range.step = 0.0;

        // Parameter descriptors
        rcl_interfaces::msg::ParameterDescriptor accel_desc;
        accel_desc.description = "Acceleration per tick (m/s^2)";
        accel_desc.floating_point_range.push_back(range);

        rcl_interfaces::msg::ParameterDescriptor brake_desc;
        brake_desc.description = "Brake force per tick (m/s^2)";
        brake_desc.floating_point_range.push_back(range);

        rcl_interfaces::msg::ParameterDescriptor max_desc;
        max_desc.description = "Maximum allowed speed before crash (km/h)";
        max_desc.floating_point_range.push_back(range);

        // Declare parameters with defaults
        this->declare_parameter<double>("acceleration", 15.0, accel_desc);
        this->declare_parameter<double>("brake_force", 3.0, brake_desc);
        this->declare_parameter<double>("max_speed", 200.0, max_desc);

        // Timer callback every 1 second
        timer_ = this->create_wall_timer(
            std::chrono::seconds(1),
            std::bind(&CarSpeedNode::timer_callback, this)
        );
    }

private:
    void timer_callback()
    {
        double accel = this->get_parameter("acceleration").as_double();
        double brake = this->get_parameter("brake_force").as_double();
        double max_speed = this->get_parameter("max_speed").as_double();

        // Update speed
        speed_ += accel - brake;

        // Cause & effect logic
        if (speed_ > max_speed) {
            RCLCPP_ERROR(this->get_logger(),
                "💥 Congratulations, you went so fast, and hit a tree. Your license has been revoked.");
            speed_ = max_speed; // clamp
            rclcpp::shutdown(); // ends the program after crash
        } else if (speed_ < 0) {
            speed_ = 0; // clamp
            RCLCPP_INFO(this->get_logger(), "🚗 Current speed: %.2f km/h", speed_);
        } else {
            // Normal display
            RCLCPP_INFO(this->get_logger(), "🚗 Current speed: %.2f km/h", speed_);

            // Extra caution message at dangerous speeds
            if (speed_ > 140.0) {
                RCLCPP_WARN(this->get_logger(), "⚠️ Car is too fast, please, slow down!");
            }
        }
    }

    double speed_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<CarSpeedNode>());
    rclcpp::shutdown();
    return 0;
}

