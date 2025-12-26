Project Name: Hotel Service ROS2 Demo
Made by: Akmal Hakim Bin Azuan!

==========================================

Description:
This ROS2 project demonstrates:

A Publisher/Subscriber system (greeting_publisher.py and greeting_subscriber.py).

A Service/Client system (hotel_service_server.py and hotel_service_client.py).

The service simulates a hotel menu where the client can request food, drinks, or customer service.

=========================================

How to run:
1) Paste the bottom lines into the terminal:-
cd ~/ros2_ws
colcon build
source install/setup.bash

2) For the PubSub, use:
[Terminal 1]
ros2 run py_pubsub_hotel_akmal greeting_publisher
[Terminal 2]
ros2 run py_pubsub_hotel_akmal greeting_subscriber

3) For the hotel service, try running:
[Terminal 1]
ros2 run py_server_hotel_akmal hotel_service_server
[Terminal 2]
ros2 run py_server_hotel_akmal hotel_service_client 0 0

You can explore the menu by changing the variables,
for example: 
ros2 run py_server_hotel_akmal hotel_service_client 1 1 (Orders a food)
ros2 run py_server_hotel_akmal hotel_service_client 2 1
(Orders a drink)

Have fun!

========================================
