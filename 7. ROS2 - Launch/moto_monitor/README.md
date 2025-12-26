🏍️ Moto Monitor — ROS2 Parameter Monitoring Project

Course Title: ROS2
Week: 7
Topic: Monitoring for Parameter Changes
Student Name: Akmal Hakim Bin Azuan
Batch: 1

### 📘 Overview

This project demonstrates real-time parameter monitoring in ROS2 (C++), featuring two main nodes:

🏎️ moto_control_node — simulates motorcycle telemetry and updates parameters dynamically.

🧭 moto_monitor_node — monitors parameter changes in real-time and displays alerts.

It provides an interactive motorcycle dashboard simulation with rqt sliders for controlling speed, brake pressure, lean angle, and more.

### ⚙️ Features

✅ Live parameter updates using ROS2 ParameterEventHandler.
⚙️ Dynamic simulation — Speed, RPM, Gear, Mode, Lean Angle, Temperature.
🧩 Emoji feedback for better visualization.
🖱️ User control through rqt sliders.
⚠️ Automatic alerts for overspeed, overheating, excessive lean, and engine stall.

### 🚀 Execution Steps

# Before running, compile and source your workspace:
cd ~/ros2_ws
colcon build --packages-select moto_monitor
source install/setup.bash

Then open three terminals:

# Terminal 1:
ros2 run moto_monitor moto_control_node

# Terminal 2:
ros2 run moto_monitor moto_monitor_node

# Terminal 3:
rqt
💡 Use the sliders in rqt to adjust parameters interactively.

### 📊 Parameters and Descriptions
Parameter	Description
/speed_kmh	Represents the motorcycle’s current speed in km/h.
/rpm	        Current revolutions per minute of the engine.
/gear	        Indicates the current gear position (1–6).
/mode	        Riding mode such as Eco, Sport, or Cruise.
/lean_angle	Represents the current lean or tilt angle in degrees.
/temp_engine	Monitors the engine temperature in °C.
/brake_pressure	Represents brake intensity in percentage (0–100%).

### 🖥️ Expected Output
When increasing speed → updates in speed, RPM, gear, and mode.
When braking too hard → 🛑 Engine stall warning.
When leaning too much → ⚠️ Skid or crash warnings.
When overspeeding → 💥 Fatal crash or explosion message (simulation).

### 📂 Project Folder Structure
~/ros2_ws/src/Akmal_Assignment_6/moto_monitor/
├── src/
│   ├── moto_control_node.cpp
│   └── moto_monitor_node.cpp
├── CMakeLists.txt
├── package.xml
└── README.md

### 💬 Reflection
This project taught the fundamentals of parameter event handling in ROS2, including how to:
Subscribe and react to changing values.
Integrate dynamic parameter updates in real-time.
Use rqt for live simulation and testing.

