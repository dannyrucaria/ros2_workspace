from setuptools import find_packages, setup

package_name = 'py_pubsub_hotel_akmal'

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
    description='Publisher and Subscriber using Name.msg',
    license='Apache License 2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
        'hotel_service_server = py_pubsub_hotel_akmal.hotel_service_server:main',
        'hotel_service_client = py_pubsub_hotel_akmal.hotel_service_client:main',
        'greeting_publisher = py_pubsub_hotel_akmal.greeting_publisher:main',
        'greeting_subscriber = py_pubsub_hotel_akmal.greeting_subscriber:main',
        ],
    },
)
