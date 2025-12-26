# Car Speed Controller Simulation
# Made by Akmal Hakim Bin Azuan
# 25/9/2025 - Assignment 2

## Description
This package simulates a car speed controller in ROS2. It allows users to adjust parameters such as acceleration, brake force, and maximum speed, and observe the car’s behavior in real time.  
The simulation includes **cause & effect logic**:
- If speed exceeds a dangerous limit, a warning appears.
- If speed exceeds `max_speed`, the car "crashes" and the simulation ends.
- Speed is clamped to 0 if it goes negative.

---

## Package Structure

car_speed_controller/
├── CMakeLists.txt
├── package.xml
├── src/
│ └── car_speed_node.cpp
├── launch/
│ └── car_speed_launch.py
└── config/
└── car_params.yaml

- `src/car_speed_node.cpp`: The main C++ node handling speed updates and parameters.  
- `launch/car_speed_launch.py`: Launch file to start the node.  
- `config/car_params.yaml`: Parameters for acceleration, brake force, and max speed.  

---

## Compiling Instructions
cd ~/ros2_ws
colcon build --packages-select car_speed_controller
source install/setup.bash

## Running The Simulation
Terminal 1
ros2 launch car_speed_controller car_speed_launch.py

Terminal 2
rqt
(Go to the Plugins > Configuration > Dynamic Reconfiguration, change values at the sliders)

## Results
You should see the car speed printed in the terminal every second.
Warnings and crash messages will appear depending on the speed:
Speed > 120 km/h: "⚠️ Car is too fast, please, slow down!"
Speed > max_speed: "💥 Congratulations, you went so fast, and hit a tree. Your license has been revoked."
Speed < 0 km/h: Speed is set to 0 again. No messages.

## Changing Parameters at Runtime
In Terminal 2, you can dynamically change the values with:
ros2 param list /car_speed_node

ros2 param set /car_speed_node acceleration 20.0
ros2 param set /car_speed_node brake_force 5.0
ros2 param set /car_speed_node max_speed 180.0

To check the current values:
ros2 param get /car_speed_node acceleration
ros2 param get /car_speed_node brake_force
ros2 param get /car_speed_node max_speed

Alternatively, you can edit the config/car_params.yaml before launching the node.
As in the YAML file:
car_speed_node:
  ros__parameters:
    acceleration: 15.0
    brake_force: 3.0
    max_speed: 200.0

## Notes
The node updates speed every 1 second.
It demonstrates ROS2 parameters, timers, and logging.
The simulation stops automatically if the car "crashes".
