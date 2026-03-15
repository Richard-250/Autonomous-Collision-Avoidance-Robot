
This converts the measured echo time into centimeters.

---

### 2. Obstacle Detection

If the detected distance is greater than the safe threshold:

- The robot moves forward.

If the distance is smaller than the threshold:

- The robot stops
- Reverses slightly
- Scans both directions
- Selects the safest direction

---

### 3. Environmental Scanning

A servo motor rotates the ultrasonic sensor to analyze surroundings:

- Left scan (~150°)
- Right scan (~30°)

Distances are compared to determine the best direction.

---

### 4. Movement Control

Motor driver pins control the robot's motion:

- Move Forward
- Move Backward
- Turn Left
- Turn Right
- Stop

Motor speed is controlled using **PWM signals**.

---

### 5. LED Indicators

LED signals help visualize robot behavior:

- Front LEDs: active movement
- Rear LED: stopping
- Blinking signals: reversing and turning indicators

---

## Demonstration

A demonstration video showing the robot navigating and avoiding obstacles is included in the repository.

The robot autonomously:

- Detects objects
- Reverses when blocked
- Scans its environment
- Chooses the safest direction
- Continues navigation

---

## Technologies Used

- Arduino
- Embedded C / C++
- Ultrasonic Sensors
- Servo Motor Control
- Robotics Control Systems
- Autonomous Navigation Algorithms

---

## Applications

This type of system can be applied to:

- Autonomous mobile robots
- Smart robotic vehicles
- Warehouse robotics
- Industrial automation robots
- Educational robotics platforms

---

## Future Improvements

Potential improvements for this system include:

- Integration with AI-based navigation
- Computer vision obstacle detection
- Simultaneous localization and mapping (SLAM)
- Integration with ROS (Robot Operating System)
- Autonomous path planning algorithms

---

## Author

Developed by **Pop Rich**

AI • Robotics • Embedded Systems Engineer
