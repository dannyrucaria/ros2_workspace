from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='batmobile_perception',
            executable='color_node2',
            name='red_detector',
            namespace='red',
            remappings=[('image_raw', '/image_raw')],
        ),
        Node(
            package='batmobile_perception',
            executable='color_node2',
            name='green_detector',
            namespace='green',
            remappings=[('image_raw', '/image_raw')],
        ),
        Node(
            package='batmobile_perception',
            executable='color_node2',
            name='blue_detector',
            namespace='blue',
            remappings=[('image_raw', '/image_raw')],
        ),
    ])

