# 🎭 ASSIGNMENT 4 - Stage Performance Action System  
*(It was either this or something about cars again… oh, made by me!)*

---

## 🧩 Planning

The goal of this project is to design and demonstrate a simple **Action Server–Client interaction** called **Stage Performance**, where:

- The **server** manages a list of performers and simulates their stage acts.  
- The **client** sends performance requests and can **cancel them midway**.

This project demonstrates the essential flow of a **ROS 2 Action System**, focusing on interaction, feedback, and graceful shutdown handling.

---

## 🛠️ Development

The following are the files needed and their structure:

ros2_ws/
└── src/
├── stage_performance_interfaces/
│ └── action/
│ └── StagePerformance.action
└── stage_performance_server/
├── package.xml
├── setup.py
└── stage_performance_server/
├── stage_performance_server_node.py
└── stage_performance_client_node.py


---

## 🚀 Execution

Before running the files, the user must execute these lines to compile and prepare the workspace:

```
cd ~/ros2_ws
colcon build --packages-select stage_performance_interfaces
colcon build --packages-select stage_performance_server
source install/setup.bash

```

After that, open two terminals and run the following commands:

```
🖥️ Terminal 1 – Run the Server
ros2 run stage_performance_server stage_performance_server

🎬 Terminal 2 – Send a Goal to the Server
ros2 action send_goal /stage_performance stage_performance_interfaces/action/StagePerformance "{performer_list: ['Alice', 'Bob', 'Charlie', 'Akmal']}"

```

🎤 Alternative Execution (Custom Client)

You can also run the client manually using: ros2 run stage_performance_server stage_performance_client

You will then be prompted to enter your own custom performer names separated by commas, as shown in the example below:

Enter performer names separated by commas: Alice, Bob, Charlie, Akmal

This will send your list directly to the server, which will begin the stage performance sequence and publish feedback for each performer.

✋ Bonus Feature – Graceful Shutdown

When executing Ctrl + C on the server side, it will display a graceful shutdown message like this:

```
[INFO] [stage_performance_server]: Server shutting down gracefully...
```

This ensures the server exits without any additional errors, avoiding the common ROS 2 context shutdown issue.

🧠 Summary

✅ Demonstrates Action Server–Client communication
✅ Supports feedback and goal cancellation
✅ Handles graceful shutdown safely
✅ Custom performer list input from client or CLI
✅ Clean and easy to run in ROS 2 Humble

📜 End Note

This project was developed as part of Assignment 4 to explore the concepts of ROS 2 Actions and provide a simple, fun demonstration of real-time goal handling through a “Stage Performance” theme.
