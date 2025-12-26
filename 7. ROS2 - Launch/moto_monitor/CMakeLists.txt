cmake_minimum_required(VERSION 3.8)
project(moto_monitor)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

add_executable(moto_monitor_node src/moto_monitor_node.cpp)
ament_target_dependencies(moto_monitor_node rclcpp)

add_executable(moto_control_node src/moto_control_node.cpp)
ament_target_dependencies(moto_control_node rclcpp)

install(TARGETS
  moto_monitor_node
  moto_control_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()

