List of CLI:

    1. Move neck: ros2 topic pub /neck_controller/commands std_msgs/msg/Float64MultiArray \
"{data: [0.1]}"

    2. Move head: ros2 topic pub /head_controller/commands std_msgs/msg/Float64MultiArray \
"{data: [1.1]}"


To move the batmobile using controller. added configuration for joystick (remap depend on joystick output).
	- Run the joy_node: ros2 run joy joy_node
	- Echo the topic to configure/remap the button: ros2 topic echo /joy 
	- Run the teleop function: ros2 run teleop_twist_joy teleop_node --ros-args --params-file ~/ros2_ws/src/batmobile2/config/ackermann_joy.yaml -r cmd_vel:=/ackermann_steering_controller/reference_unstamped