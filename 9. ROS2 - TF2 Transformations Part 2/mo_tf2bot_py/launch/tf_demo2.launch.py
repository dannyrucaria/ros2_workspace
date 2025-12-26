from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([

        # TF Broadcaster 2
        Node(
            package='mo_tf2bot_py',
            executable='robot_tf_broadcaster2',
            name='robot_tf_broadcaster2',
            output='screen'
        ),

        # TF Listener 2
        Node(
            package='mo_tf2bot_py',
            executable='robot_tf_listener2',
            name='robot_tf_listener2',
            output='screen'
        ),

        # RViz2
        Node(
            package='rviz2',
            executable='rviz2',
            name='rviz2',
            arguments=[
                '-d',
                '/home/adalwolfer/ros2_ws/src/mo_tf2bot_py/rviz/morobot.rviz'
            ],
        ),
    ])

