
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include "webpage.h"

// =====================================
// RA06 SIX AXIS GESTURE CONTROL
// ESP32 + PCA9685
// =====================================

// WiFi Access Point
const char* AP_SSID = "RA06_ROBOT_ARM";
const char* AP_PASSWORD = "RA06control";

// Web server
WebServer server(80);

// PCA9685
Adafruit_PWMServoDriver pwm(0x40);

// I2C pins
#define SDA_PIN 21
#define SCL_PIN 22

// Servo settings
#define SERVO_FREQ 50
#define SERVO_MIN_US 600
#define SERVO_MAX_US 2400

// Joint order:
// Base, Shoulder, Elbow, Wrist1, Wrist2, Claw

const int servoChannel[6] = {5, 4, 3, 2, 1, 0};

// Calibrated home positions
int homeAngle[6] = {
  115, 100, 13, 85, 101, 119
};

// Current servo positions
int currentAngle[6] = {
  115, 100, 13, 85, 101, 119
};

// Target servo positions
int targetAngle[6] = {
  115, 100, 13, 85, 101, 119
};

// Conservative starting movement limits.
// Adjust only after testing each joint safely.
const int minAngle[6] = {
  95, 85, 10, 82, 98, 116
};

const int maxAngle[6] = {
  135, 115, 16, 88, 104, 135
};

// Movement timing
unsigned long lastMove = 0;
const unsigned long MOVE_INTERVAL = 20;

bool emergencyStop = false;

// =====================================
// ANGLE TO PWM CONVERSION
// =====================================

int angleToPulse(int angle) {

  angle = constrain(angle, 0, 180);

  int pulse = map(
    angle,
    0,
    180,
    SERVO_MIN_US,
    SERVO_MAX_US
  );

  return (int)(
    (pulse * 4096L * SERVO_FREQ) / 1000000L
  );
}

// =====================================
// WRITE SERVO
// =====================================

void writeServo(int joint, int angle) {

  pwm.setPWM(
    servoChannel[joint],
    0,
    angleToPulse(angle)
  );
}

// =====================================
// INITIALIZE ALL SERVOS
// =====================================

void initializeServos() {

  for (int i = 0; i < 6; i++) {

    currentAngle[i] = homeAngle[i];
    targetAngle[i] = homeAngle[i];

    writeServo(i, homeAngle[i]);

    delay(30);
  }

  Serial.println("All servos initialized.");
}

// =====================================
// SMOOTH SERVO MOVEMENT
// =====================================

void updateServos() {

  if (emergencyStop) return;

  if (millis() - lastMove < MOVE_INTERVAL) {
    return;
  }

  lastMove = millis();

  for (int i = 0; i < 6; i++) {

    if (currentAngle[i] < targetAngle[i]) {

      currentAngle[i]++;

      writeServo(i, currentAngle[i]);

    }

    else if (currentAngle[i] > targetAngle[i]) {

      currentAngle[i]--;

      writeServo(i, currentAngle[i]);

    }
  }
}

// =====================================
// UPDATE TARGET ANGLE
// =====================================

void setJointTarget(int joint, int angle) {

  if (joint < 0 || joint >= 6) return;

  targetAngle[joint] = constrain(
    angle,
    minAngle[joint],
    maxAngle[joint]
  );
}

// =====================================
// DASHBOARD HOME PAGE
// =====================================

void handleRoot() {

  server.send_P(
    200,
    "text/html",
    webpage
  );
}

// =====================================
// GESTURE COMMAND
// =====================================

void handleGesture() {

  if (emergencyStop) {

    server.send(
      423,
      "text/plain",
      "ARM STOPPED"
    );

    return;
  }

  // Base
  if (server.hasArg("base")) {

    setJointTarget(
      0,
      server.arg("base").toInt()
    );
  }

  // Shoulder
  if (server.hasArg("shoulder")) {

    setJointTarget(
      1,
      server.arg("shoulder").toInt()
    );
  }

  // Elbow (optional)
  if (server.hasArg("elbow")) {

    setJointTarget(
      2,
      server.arg("elbow").toInt()
    );
  }

  // Wrist 1 (optional)
  if (server.hasArg("wrist1")) {

    setJointTarget(
      3,
      server.arg("wrist1").toInt()
    );
  }

  // Wrist 2 (optional)
  if (server.hasArg("wrist2")) {

    setJointTarget(
      4,
      server.arg("wrist2").toInt()
    );
  }

  // Claw
  if (server.hasArg("claw")) {

    setJointTarget(
      5,
      server.arg("claw").toInt()
    );
  }

  server.send(
    200,
    "text/plain",
    "GESTURE ACCEPTED"
  );
}

// =====================================
// LIVE JOINT STATUS
// =====================================

void handleStatus() {

  String json = "{\"angles\":[";

  for (int i = 0; i < 6; i++) {

    json += String(currentAngle[i]);

    if (i < 5) {
      json += ",";
    }
  }

  json += "],\"targets\":[";

  for (int i = 0; i < 6; i++) {

    json += String(targetAngle[i]);

    if (i < 5) {
      json += ",";
    }
  }

  json += "],\"stopped\":";

  json += emergencyStop ? "true" : "false";

  json += "}";

  server.send(
    200,
    "application/json",
    json
  );
}

// =====================================
// EMERGENCY STOP
// =====================================

void handleStop() {

  emergencyStop = true;

  // Hold current servo positions
  for (int i = 0; i < 6; i++) {

    targetAngle[i] = currentAngle[i];
  }

  Serial.println("!!! EMERGENCY STOP !!!");

  server.send(
    200,
    "text/plain",
    "SERVO MOTION HALTED"
  );
}

// =====================================
// RESET STOP / RETURN HOME
// =====================================

void handleHome() {

  emergencyStop = false;

  for (int i = 0; i < 6; i++) {

    targetAngle[i] = homeAngle[i];
  }

  server.send(
    200,
    "text/plain",
    "RETURNING HOME"
  );
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("==============================");
  Serial.println("RA06 GESTURE CONTROL SYSTEM");
  Serial.println("==============================");

  // Initialize I2C
  Wire.begin(
    SDA_PIN,
    SCL_PIN
  );

  // Initialize PCA9685
  pwm.begin();

  pwm.setPWMFreq(SERVO_FREQ);

  delay(500);

  // Initialize servos
  initializeServos();

  // Start WiFi Access Point
  WiFi.mode(WIFI_AP);

  WiFi.softAP(
    AP_SSID,
    AP_PASSWORD
  );

  IPAddress IP = WiFi.softAPIP();

  Serial.println();
  Serial.println("WiFi AP STARTED");

  Serial.print("SSID: ");
  Serial.println(AP_SSID);

  Serial.print("PASSWORD: ");
  Serial.println(AP_PASSWORD);

  Serial.print("Dashboard IP: ");
  Serial.println(IP);

  // Register HTTP endpoints
  server.on(
    "/",
    HTTP_GET,
    handleRoot
  );

  server.on(
    "/gesture",
    HTTP_GET,
    handleGesture
  );

  server.on(
    "/status",
    HTTP_GET,
    handleStatus
  );

  server.on(
    "/stop",
    HTTP_GET,
    handleStop
  );

  server.on(
    "/home",
    HTTP_GET,
    handleHome
  );

  server.begin();

  Serial.println();
  Serial.println("HTTP SERVER READY");
  Serial.println("==============================");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  server.handleClient();

  updateServos();

}
