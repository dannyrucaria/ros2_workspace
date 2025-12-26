from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='ah_tf2cast_py',
            executable='hotwheels_broadcaster1',
            name='hotwheels_broadcaster1',
            arguments=['hotwheel1', '0.4', '0.7', '1.2', '10', '5', '0']
        ),
        Node(
            package='ah_tf2cast_py',
            executable='hotwheels_broadcaster2',
            name='hotwheels_broadcaster2',
            arguments=['hotwheel2', '-0.6', '1.1', '0.8', '-15', '0', '30']
        ),
        Node(
            package='ah_tf2cast_py',
            executable='hotwheels_broadcaster3',
            name='hotwheels_broadcaster3',
            arguments=['hotwheel3', '-0.4', '0.5', '0.7', '-10', '20', '-15']
        ),
        Node(
            package='ah_tf2cast_py',
            executable='static_hotwheels_broadcaster',
            name='static_hotwheels_broadcast',
            arguments=['static_hotwheel', '1.3', '-0.2', '0.4', '5', '15', '-20']
        ),
        Node(
            package='rviz2',
            executable='rviz2',
            name='rviz2',
            arguments=['-d', '/home/adalwolfer/ros2_ws/src/ah_tf2cast_py/rviz/hotwheels_config.rviz']
        ),
    ])

