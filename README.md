# 🤖 Robotic Arm Control Using OpenCV & ESP32 (6 Servo Motors)

An AI-powered robotic arm control system that uses **computer vision and hand gesture recognition** to control a 6-servo robotic arm in real time.

The project integrates OpenCV-based hand tracking with an ESP32 microcontroller to translate human hand movements and gestures into robotic arm movements.

## 🚀 Project Overview

This project aims to make robotic arm control more intuitive by allowing users to interact with a physical robotic arm using natural hand movements instead of relying entirely on manual controllers.

A camera captures the user's hand movements, computer vision processes the gestures, and the ESP32 receives control commands to operate the servo motors.

## ✨ Key Features

- **Real-Time Hand Tracking:** Detects and tracks hand movements using computer vision.
- **Gesture Recognition:** Recognizes hand gestures for intuitive robotic control.
- **6-Servo Motor Control:** Controls six servo motors for multiple robotic arm movements.
- **ESP32 Integration:** Communicates with the ESP32 for hardware-level motor control.
- **OpenCV Processing:** Uses image processing to capture and analyze hand movements.
- **Serial Communication:** Transfers control commands between Python and ESP32.
- **Human-Robot Interaction:** Enables contactless robotic arm operation.

## 🛠️ Tech Stack

| Category | Technologies |
|---|---|
| Programming Language | Python, C++ |
| Computer Vision | OpenCV |
| Hand Tracking | MediaPipe |
| Microcontroller | ESP32 |
| Hardware Control | Servo Motors |
| Communication | Serial Communication (PySerial) |
| Development Environment | VS Code |

## 🏗️ System Architecture

```text
       Human Hand
           |
           v
       Webcam Input
           |
           v
    OpenCV Processing
           |
           v
    MediaPipe Hand Tracking
           |
           v
    Gesture Recognition
           |
           v
    Python Control Logic
           |
           v
    Serial Communication
           |
           v
         ESP32
           |
           v
     6 Servo Motors
           |
           v
      Robotic Arm
```

## 📂 Project Structure

```text
RoboticArm_ESP32/
│
├── main.py                 # Python control application
├── requirements.txt        # Python dependencies
├── test_serial.py          # Serial communication testing
│
├── esp32_code/
│   └── robotic_arm.ino     # ESP32 motor control firmware
│
├── assets/
│   └── project_images/     # Project images
│
└── README.md
```

*Note: Adjust the folder structure above to match the actual files in your repository.*

## ⚙️ Installation & Setup

### 1. Clone the Repository

```bash
git clone https://github.com/Subhashish-dev11/RoboticArmControlByOpenCV-6servo-.git
```

```bash
cd RoboticArmControlByOpenCV-6servo-
```

### 2. Create a Virtual Environment

```bash
python3 -m venv venv
```

Activate it on macOS/Linux:

```bash
source venv/bin/activate
```

### 3. Install Dependencies

```bash
pip install opencv-python mediapipe pyserial
```

### 4. Connect the ESP32

- Connect the ESP32 to your computer through USB.
- Upload the robotic arm firmware to the ESP32.
- Connect the six servo motors according to your hardware wiring.
- Verify the serial communication port and baud rate.

### 5. Run the Application

```bash
python3 main.py
```

*Make sure to use the correct Python entry-point filename from your repository.*

## 🔌 Hardware Requirements

- ESP32 Development Board
- 6 Servo Motors
- Robotic Arm Mechanical Structure
- USB Cable
- Webcam
- External regulated power supply suitable for the servos
- Connecting wires

**Important:** Do not power multiple servo motors directly from the ESP32's 3.3V pin. Use a suitable external power supply and ensure a common ground.

## 🎯 Applications

- Human-Robot Interaction
- Gesture-Based Automation
- Educational Robotics
- Computer Vision Applications
- Smart Industrial Automation
- Assistive Robotic Systems

## 🔮 Future Improvements

- Advanced hand gesture recognition.
- Improved movement accuracy and servo calibration.
- Wireless communication between the computer and ESP32.
- AI-based gesture classification.
- Real-time robotic arm monitoring dashboard.
- Integration with additional robotic automation systems.

## 👨‍💻 Author

**Subhashish Mohanty**

- GitHub: [@Subhashish-dev11](https://github.com/Subhashish-dev11)
- LinkedIn: [Connect with me](https://www.linkedin.com/in/subhashish-mohanty-302608341/)

---

⭐ If you find this project interesting, consider giving the repository a star!

**Built with Python, OpenCV, MediaPipe, ESP32, and Robotics.**