## launch_vehicle_a7
# 🏎️ & 🏍️ ROS2 Vehicle Simulation Launcher

Course Title: ROS2
Week: 8
Topic: Multi-Vehicle Launch & Parameter Control
Student Name: Akmal Hakim Bin Azuan
Batch: 1

## 📘 Overview

This package provides a modular ROS2 launch system to simulate cars and motorcycles with real-time parameter controls:

# 🚗 Car Simulation

car_speed_node — Simulates car speed dynamically with acceleration, brake force, and max speed.

# 🏍️ Motorcycle Simulation

moto_control_node — Simulates motorcycle telemetry (speed, brake pressure, lean angle).

moto_monitor_node — Monitors motorcycle parameters in real-time and provides alerts.

The main launch file (main_launch_vehicle_a7.launch.py) automatically selects which vehicle to launch using the vehicle_type argument.

## ⚙️ Features

✅ Modular launch system with vehicle selection (car or moto)
⚡ Real-time parameter overrides via CLI (acceleration, brake_force, max_speed, speed_kmh, brake_pressure, lean_angle)
🧩 Interactive dashboard simulation using rqt sliders
🚨 Automatic warnings for overspeed, excessive lean, or engine stall
🎨 Emoji-based telemetry feedback for instant visualization

## 🚀 Execution Steps
1️⃣ Build workspace:
cd ~/ros2_ws
colcon build --packages-select car_speed_controller moto_monitor launch_vehicle_a7
source install/setup.bash

ros2 launch launch_vehicle_a7 main_launch_vehicle_a7.launch.py vehicle_type:=both

2️⃣ Launch the main vehicle system (Car example):
ros2 launch launch_vehicle_a7 main_launch_vehicle_a7.launch.py vehicle_type:=car acceleration:=50.0 brake_force:=5.0 max_speed:=200.0
(In another terminal, run rqt)

3️⃣ Launch the main vehicle system (Motorcycle example):
ros2 launch launch_vehicle_a7 main_launch_vehicle_a7.launch.py vehicle_type:=moto speed_kmh:=60.0 brake_pressure:=20.0 lean_angle:=15.0
(In another terminal, run rqt)

4️⃣ Optional: launch module-only for car or moto:
ros2 launch launch_vehicle_a7 module_car.launch.py acceleration:=60.0 max_speed:=220.0
ros2 launch launch_vehicle_a7 module_moto.launch.py speed_kmh:=80.0 brake_pressure:=25.0 lean_angle:=10.0

💡 Tip: Use --show-args to see available launch arguments:
ros2 launch launch_vehicle_a7 module_car.launch.py --show-args
ros2 launch launch_vehicle_a7 module_moto.launch.py --show-args

## 📊 Parameters and Descriptions

# 🚗 Car Simulation Parameters

Parameter	Description
/acceleration	Acceleration per tick (m/s²)
/brake_force	Brake deceleration per tick (m/s²)
/max_speed	Maximum allowed speed before crash (km/h)

# 🏍️ Motorcycle Simulation Parameters

Parameter	Description
/speed_kmh	Current motorcycle speed (km/h)
/brake_pressure	Brake intensity (0–100%)
/lean_angle	Motorcycle lean/tilt angle (°)
/rpm		Engine revolutions per minute
/gear		Current gear (1–6)
/mode		Riding mode: Eco, Sport, Cruise
/temp_engine	Engine temperature (°C)

## 🖥️ Expected Output

# Car

🚗 Current speed updated every tick
⚠️ Warnings for dangerous speeds
💥 Fatal crash messages when exceeding max speed

# Motorcycle

🏍️ Speed, RPM, Gear, and Mode updates
🛑 Engine stall warnings
⚠️ Skidding or lean angle alerts
🔥 Engine overheating notifications

## 📂 Project Folder Structure

~/ros2_ws/src/launch_vehicle_a7/
├── config/
│   ├── car_params.yaml
│   └── moto_params.yaml
├── launch/
│   ├── main_launch_vehicle_a7.launch.py
│   ├── module_car.launch.py
│   └── module_moto.launch.py
├── CMakeLists.txt
├── package.xml
└── README.md

## 💬 Reflection

This assignment demonstrated:

How to modularize ROS2 launch files for multiple vehicles.
How to override parameters via CLI dynamically.
Integration of real-time telemetry monitoring and alerts.
The value of namespace isolation (car_ns and moto_ns) for modular testing.
How to make a fun, interactive simulation using ROS2 nodes and rqt sliders.
