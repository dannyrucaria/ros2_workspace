from setuptools import find_packages, setup
import os
from glob import glob

package_name = 'mo_tf2bot_py'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        (os.path.join('share', package_name, 'launch'), glob('launch/*.launch.py')),
        (os.path.join('share', package_name, 'meshes'), glob('meshes/*')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='adalwolfer',
    maintainer_email='adalwolfer@todo.todo',
    description='TODO: Package description',
    license='Apache-2.0',
    extras_require={
        'test': [
            'pytest',
        ],
    },
    entry_points={
        'console_scripts': [
            'robot_tf_broadcaster = mo_tf2bot_py.robot_tf_broadcaster:main',
            'robot_tf_broadcaster2 = mo_tf2bot_py.robot_tf_broadcaster2:main',
            'robot_tf_listener = mo_tf2bot_py.robot_tf_listener:main',
            'robot_tf_listener2 = mo_tf2bot_py.robot_tf_listener2:main',
        ],
    },
)
