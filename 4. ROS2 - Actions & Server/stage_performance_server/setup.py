from setuptools import find_packages, setup

package_name = 'stage_performance_server'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='adalwolfer',
    maintainer_email='adalwolfer@todo.todo',
    description='TODO: Package description',
    license='TODO: License declaration',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
                    'stage_performance_server = stage_performance_server.stage_performance_server_node:main',
            'stage_performance_client = stage_performance_server.stage_performance_client_node:main',
        ],
    },
)
