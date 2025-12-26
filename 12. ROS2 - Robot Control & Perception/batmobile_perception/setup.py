from setuptools import find_packages, setup
import os
from glob import glob

package_name = 'batmobile_perception'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        (os.path.join('share', package_name, 'launch'), glob('launch/*')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='enders',
    maintainer_email='enderaaj_singh@gmail.com',
    description='TODO: Package description',
    license='TODO: License declaration',
    extras_require={
        'test': [
            'pytest',
        ],
    },
    entry_points={
        'console_scripts': [
            'aruco_node = batmobile_perception.aruco_node:main',
            'qr_node = batmobile_perception.qr_node:main',
            'color_node = batmobile_perception.color_node:main',
            'text_node = batmobile_perception.text_node:main',
            'object_node = batmobile_perception.object_node:main',
            'object_node2 = batmobile_perception.object_node2:main',
        ],
    },
)
