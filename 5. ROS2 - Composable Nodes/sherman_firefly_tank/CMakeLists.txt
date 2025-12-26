cmake_minimum_required(VERSION 3.8)
project(sherman_firefly_tank)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(std_msgs REQUIRED)

# === Battle Display ===
add_library(battle_display SHARED src/battle_display.cpp)
ament_target_dependencies(battle_display rclcpp rclcpp_components std_msgs)
rclcpp_components_register_node(battle_display PLUGIN "sherman_firefly_tank::BattleDisplay" EXECUTABLE battle_display_exe)

# === Armor Sensor ===
add_library(armor_sensor SHARED src/armor_sensor.cpp)
ament_target_dependencies(armor_sensor rclcpp rclcpp_components std_msgs)
rclcpp_components_register_node(armor_sensor PLUGIN "sherman_firefly_tank::ArmorSensor" EXECUTABLE armor_sensor_exe)

# === Fuel Sensor ===
add_library(fuel_sensor SHARED src/fuel_sensor.cpp)
ament_target_dependencies(fuel_sensor rclcpp rclcpp_components std_msgs)
rclcpp_components_register_node(fuel_sensor PLUGIN "sherman_firefly_tank::FuelSensor" EXECUTABLE fuel_sensor_exe)

# === Movement Sensor ===
add_library(movement_sensor SHARED src/movement_sensor.cpp)
ament_target_dependencies(movement_sensor rclcpp rclcpp_components std_msgs)
rclcpp_components_register_node(movement_sensor PLUGIN "sherman_firefly_tank::MovementSensor" EXECUTABLE movement_sensor_exe)

# === Health Sensor ===
add_library(health_sensor SHARED src/health_sensor.cpp)
ament_target_dependencies(health_sensor rclcpp rclcpp_components std_msgs)
rclcpp_components_register_node(health_sensor PLUGIN "sherman_firefly_tank::HealthSensor" EXECUTABLE health_sensor_exe)

# === Refill Node ===
add_library(refill SHARED src/refill.cpp)
ament_target_dependencies(refill rclcpp rclcpp_components std_msgs)
rclcpp_components_register_node(refill PLUGIN "sherman_firefly_tank::RefillNode" EXECUTABLE refill_exe)

# === Repair Node ===
add_library(repair SHARED src/repair.cpp)
ament_target_dependencies(repair rclcpp rclcpp_components std_msgs)
rclcpp_components_register_node(repair PLUGIN "sherman_firefly_tank::RepairNode" EXECUTABLE repair_exe)

# === Install ===
install(TARGETS
  battle_display
  armor_sensor
  fuel_sensor
  movement_sensor
  health_sensor
  refill
  repair
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
