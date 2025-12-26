from launch import LaunchDescription
from launch_ros.actions import Node
import os

def generate_launch_description():
    config = os.path.join(
        os.path.dirname(__file__),
        '..',
        'config',
        'car_params.yaml'
    )

    return LaunchDescription([
        Node(
            package='car_speed_controller',
            executable='car_speed_node',
            name='car_speed_node',
            output='screen',
            parameters=[config]
        )
    ])

