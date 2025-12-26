from setuptools import find_packages, setup
import os
from glob import glob

package_name = 'ah_tf2cast_py'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        (os.path.join('share', package_name, 'launch'), glob('launch/*.py')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='adalwolfer',
    maintainer_email='adalwolfer@todo.todo',
    description='TODO: Package description',
    license='TODO: License declaration',
    extras_require={
        'test': [
            'pytest',
        ],
    },
    entry_points={
        'console_scripts': [
                    'hotwheels_broadcaster1 = ah_tf2cast_py.hotwheels_broadcaster1:main',
                    'hotwheels_broadcaster2 = ah_tf2cast_py.hotwheels_broadcaster2:main',
                    'hotwheels_broadcaster3 = ah_tf2cast_py.hotwheels_broadcaster3:main',
                    'static_hotwheels_broadcaster = ah_tf2cast_py.static_hotwheels_broadcaster:main',
        ],
    },
)
