import os
from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    pkg_share = get_package_share_directory('rpg_boss_base')
    config = os.path.join(pkg_share, 'config', 'battle_params.yaml')

    return LaunchDescription([
        Node(
            package='rpg_boss_base',
            executable='rpg_battle_node',
            name='rpg_battle_node',
            output='screen',
            parameters=[config]
        )
    ])

