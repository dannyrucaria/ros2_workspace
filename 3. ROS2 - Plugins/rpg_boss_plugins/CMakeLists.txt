cmake_minimum_required(VERSION 3.8)
project(rpg_boss_plugins)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rpg_boss_base REQUIRED)

# Include directories
include_directories(
  include
  ${CMAKE_SOURCE_DIR}/../rpg_boss_base/include
)

# -------------------------
# Player plugin library
# -------------------------
add_library(player_plugins SHARED
  src/player_plugin.cpp
)

target_include_directories(player_plugins PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(player_plugins
  rclcpp
  pluginlib
  rpg_boss_base
)

# -------------------------
# Boss plugin library
# -------------------------
add_library(boss_plugins SHARED
  src/boss_plugin.cpp
)

target_include_directories(boss_plugins PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(boss_plugins
  rclcpp
  pluginlib
  rpg_boss_base
)

# Export plugin descriptions
pluginlib_export_plugin_description_file(rpg_boss_plugins plugins.xml)

# Install libraries
install(TARGETS player_plugins boss_plugins
  DESTINATION lib
)

# Install headers
install(DIRECTORY include/
  DESTINATION include
)

# Install plugins.xml
install(
  FILES plugins.xml
  DESTINATION share/${PROJECT_NAME}
)

# Linting and tests
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_export_include_directories(include)
ament_package()

