from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, GroupAction
from launch.conditions import IfCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution, PythonExpression
from launch_ros.substitutions import FindPackageShare
from launch_ros.actions import PushRosNamespace

def generate_launch_description():
    vehicle_type_arg = DeclareLaunchArgument(
        'vehicle_type',
        default_value='both',
        description='Select which vehicle module to launch: car, moto, or both'
    )

    # Locate package share directory for this package
    launch_dir = PathJoinSubstitution([FindPackageShare('launch_vehicle_a7'), 'launch'])

    # Define module paths
    car_launch = PathJoinSubstitution([launch_dir, 'module_car.launch.py'])
    moto_launch = PathJoinSubstitution([launch_dir, 'module_moto.launch.py'])

    # Include Car Module
    include_car = GroupAction(
        actions=[
            PushRosNamespace('car_ns'),
            IncludeLaunchDescription(
                PythonLaunchDescriptionSource(car_launch),
                condition=IfCondition(
                    PythonExpression(["'", LaunchConfiguration('vehicle_type'), "' == 'car' or '", LaunchConfiguration('vehicle_type'), "' == 'both'"])
                )
            )
        ]
    )

    # Include Motorcycle Module
    include_moto = GroupAction(
        actions=[
            PushRosNamespace('moto_ns'),
            IncludeLaunchDescription(
                PythonLaunchDescriptionSource(moto_launch),
                condition=IfCondition(
                    PythonExpression(["'", LaunchConfiguration('vehicle_type'), "' == 'moto' or '", LaunchConfiguration('vehicle_type'), "' == 'both'"])
                )
            )
        ]
    )

    # Return LaunchDescription with both options
    return LaunchDescription([
        vehicle_type_arg,
        include_car,
        include_moto
    ])

