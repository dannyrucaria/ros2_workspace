ah_tf2cast_py – TF2 Hotwheels Broadcaster
Overview

This ROS 2 package demonstrates the use of TF2 broadcasters to publish multiple coordinate frame transformations.
Each frame represents a Hotwheel car with unique position and orientation values, visualized in RViz2.

Setup and Build Instructions
1️⃣ Terminal 1 – Build and Launch
cd ~/ros2_ws
colcon build --packages-select ah_tf2cast_py
source install/setup.bash
ros2 launch ah_tf2cast_py ah_tf2cast_launch.py

2️⃣ Terminal 2 and Onwards – Check Transforms
You can use the following commands to verify the transformations between frames:
ros2 run tf2_ros tf2_echo world hotwheel1
ros2 run tf2_ros tf2_echo world hotwheel2
ros2 run tf2_ros tf2_echo world hotwheel3
ros2 run tf2_ros tf2_echo hotwheel1 hotwheel2
ros2 run tf2_ros tf2_echo hotwheel2 hotwheel3
ros2 run tf2_ros tf2_echo hotwheel1 hotwheel3
ros2 run tf2_ros tf2_echo world static_hotwheel

Frame Relationships

The TF2 tree structure is as follows:
world
 ├── hotwheel1
 ├── hotwheel2
 │    └── hotwheel3
 └── static_hotwheel

Ok thanks and enjoy ( owo)/
