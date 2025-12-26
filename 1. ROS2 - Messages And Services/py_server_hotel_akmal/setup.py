from setuptools import find_packages, setup

package_name = 'py_server_hotel_akmal'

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
    description='Hotel Service Server using HotelService.srv',
    license='Apache License 2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
        'hotel_service_server = py_server_hotel_akmal.hotel_service_server:main',        
        'hotel_service_client = py_server_hotel_akmal.hotel_service_client:main',
        ],
    },
)
