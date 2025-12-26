from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        # TF Broadcaster node
        Node(
            package='mo_tf2bot_py',
            executable='robot_tf_broadcaster',
            name='robot_tf_broadcaster',
            output='screen'
        ),

        # TF Listener node
        Node(
            package='mo_tf2bot_py',
            executable='robot_tf_listener',
            name='robot_tf_listener',
            output='screen'
        ),
        Node(
            package='rviz2',
            executable='rviz2',
            name='rviz2',
            arguments=['-d', '/home/adalwolfer/ros2_ws/src/mo_tf2bot_py/rviz/morobot.rviz'],
        ),
    ])

