from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch_ros.actions import Node
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():

    # --- Declare launch arguments ---
    speed_arg = DeclareLaunchArgument(
        'speed_kmh',
        default_value='20.0',
        description='Initial motorcycle speed in km/h'
    )

    brake_arg = DeclareLaunchArgument(
        'brake_pressure',
        default_value='0.0',
        description='Initial brake pressure percentage (0-100)'
    )

    lean_arg = DeclareLaunchArgument(
        'lean_angle',
        default_value='0.0',
        description='Initial lean angle in degrees'
    )

    # Load YAML config (optional defaults)
    moto_config = PathJoinSubstitution([
        FindPackageShare('moto_monitor'),
        'config',
        'moto_params.yaml'
    ])

    # --- Control node (simulates telemetry) ---
    moto_control_node = Node(
        package='moto_monitor',
        executable='moto_control_node',
        name='moto_control_node',
        output='screen',
        parameters=[
            moto_config,
            {
                'speed_kmh': LaunchConfiguration('speed_kmh'),
                'brake_pressure': LaunchConfiguration('brake_pressure'),
                'lean_angle': LaunchConfiguration('lean_angle')
            }
        ]
    )

    # --- Monitor node (listens to parameters) ---
    moto_monitor_node = Node(
        package='moto_monitor',
        executable='moto_monitor_node',
        name='moto_monitor_node',
        output='screen'
    )

    return LaunchDescription([
        speed_arg,
        brake_arg,
        lean_arg,
        moto_control_node,
        moto_monitor_node
    ])

