from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch_ros.actions import Node
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    # Declare launch arguments for parameters
    accel_arg = DeclareLaunchArgument(
        'acceleration',
        default_value='15.0',
        description='Acceleration per tick (m/s^2)'
    )

    brake_arg = DeclareLaunchArgument(
        'brake_force',
        default_value='3.0',
        description='Brake force per tick (m/s^2)'
    )

    max_speed_arg = DeclareLaunchArgument(
        'max_speed',
        default_value='200.0',
        description='Maximum allowed speed (km/h)'
    )

    # Load YAML config (optional, can set defaults there too)
    car_config = PathJoinSubstitution([
        FindPackageShare('car_speed_controller'),
        'config',
        'car_params.yaml'
    ])

    # Define node
    car_node = Node(
        package='car_speed_controller',
        executable='car_speed_node',
        name='car_speed_node',
        output='screen',
        parameters=[
            car_config,  # optional YAML
            {
                'acceleration': LaunchConfiguration('acceleration'),
                'brake_force': LaunchConfiguration('brake_force'),
                'max_speed': LaunchConfiguration('max_speed')
            }
        ]
    )

    return LaunchDescription([
        accel_arg,
        brake_arg,
        max_speed_arg,
        car_node
    ])

