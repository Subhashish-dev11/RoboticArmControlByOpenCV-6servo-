
#ifndef WEBPAGE_H
#define WEBPAGE_H

const char webpage[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html lang="en">

<head>

<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">

<title>RA06 | Robotic Arm Control</title>

<!-- MEDIAPIPE LIBRARIES -->

<script src="https://cdn.jsdelivr.net/npm/@mediapipe/hands/hands.js"></script>

<script src="https://cdn.jsdelivr.net/npm/@mediapipe/drawing_utils/drawing_utils.js"></script>

<style>

* {
  margin: 0;
  padding: 0;
  box-sizing: border-box;
}

body {
  background: #080d18;
  color: #eaf3ff;
  font-family: Arial, sans-serif;
  min-height: 100vh;
}

header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 22px 5%;
  border-bottom: 1px solid #1c2a40;
  background: #0c1423;
}

.logo {
  font-size: 23px;
  font-weight: bold;
  letter-spacing: 2px;
  color: #38d9ff;
}

.logo span {
  color: white;
}

.status {
  font-size: 13px;
  color: #40e6a0;
}

.container {
  max-width: 1250px;
  margin: auto;
  padding: 30px 20px;
}

.hero {
  margin-bottom: 30px;
}

.hero h1 {
  font-size: 30px;
  margin-bottom: 9px;
}

.hero p {
  color: #8193ad;
  font-size: 14px;
}

.grid {
  display: grid;
  grid-template-columns: 1.4fr 1fr;
  gap: 20px;
}

.panel {
  background: #101b2d;
  border: 1px solid #20334d;
  border-radius: 15px;
  padding: 20px;
  min-width: 0;
}

.panel h2 {
  font-size: 17px;
  margin-bottom: 18px;
  color: #47dfff;
}

.camera-box {
  position: relative;
  background: #030812;
  border-radius: 12px;
  overflow: hidden;
  aspect-ratio: 4/3;
  display: flex;
  justify-content: center;
  align-items: center;
}

#video {
  display: none;
}

#output {
  width: 100%;
  height: 100%;
  object-fit: contain;
  display: block;
}

.camera-placeholder {
  position: absolute;
  inset: 0;
  display: flex;
  justify-content: center;
  align-items: center;
  color: #8193ad;
  text-align: center;
  font-size: 14px;
  padding: 20px;
  line-height: 1.6;
}

.controls {
  display: flex;
  gap: 12px;
  margin-top: 18px;
  flex-wrap: wrap;
}

button {
  border: none;
  padding: 13px 20px;
  border-radius: 9px;
  font-weight: bold;
  cursor: pointer;
  font-size: 13px;
}

button:disabled {
  opacity: .5;
  cursor: not-allowed;
}

.start {
  background: #19c9ed;
  color: #04101b;
}

.stop {
  background: #ed435c;
  color: white;
}

.secondary {
  background: #263852;
  color: white;
}

button:active {
  transform: scale(.97);
}

.gesture-status {
  margin-top: 17px;
  padding: 14px;
  background: #0b1422;
  border-radius: 9px;
  color: #9db1ca;
  font-size: 13px;
  line-height: 1.8;
}

.gesture-status strong {
  color: #45dcff;
}

.joints {
  display: flex;
  flex-direction: column;
  gap: 13px;
}

.joint {
  background: #0b1422;
  padding: 13px;
  border-radius: 9px;
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.joint-name {
  color: #a7bad2;
  font-size: 13px;
}

.angle {
  color: #43dcff;
  font-weight: bold;
  font-size: 15px;
}

.info {
  margin-top: 20px;
  padding: 15px;
  background: #0b1422;
  border-radius: 10px;
}

.info p {
  color: #92a7c1;
  font-size: 13px;
  line-height: 2;
}

footer {
  text-align: center;
  color: #61758e;
  padding: 35px 10px;
  font-size: 12px;
}

@media(max-width: 800px) {

  .grid {
    grid-template-columns: 1fr;
  }

  .hero h1 {
    font-size: 24px;
  }

  header {
    padding: 18px;
  }

}

</style>

</head>

<body>

<header>

  <div class="logo">
    RA06 <span>ROBOTIC ARM</span>
  </div>

  <div class="status" id="connection">
    ● ESP32 CONNECTING
  </div>

</header>

<div class="container">

  <div class="hero">

    <h1>Gesture Control Dashboard</h1>

    <p>
      SIX AXIS ROBOTIC SYSTEM /
      COMPUTER VISION INTERFACE
    </p>

  </div>

  <div class="grid">

    <section class="panel">

      <h2>LIVE VISION SYSTEM</h2>

      <div class="camera-box">

        <video id="video" autoplay playsinline muted></video>

        <canvas id="output"></canvas>

        <div class="camera-placeholder" id="placeholder">
          CAMERA OFFLINE<br><br>
          Press START VISION to activate hand tracking
        </div>

      </div>

      <div class="controls">

        <button class="start" onclick="startVision()">
          START VISION
        </button>

        <button class="secondary" onclick="stopVision()">
          DISABLE CAMERA
        </button>

        <button class="stop" onclick="stopArm()">
          EMERGENCY STOP
        </button>

      </div>

      <div class="gesture-status">

        DETECTED GESTURE:
        <strong id="gesture">WAITING</strong>

        <br>

        SYSTEM:
        <strong id="visionStatus">STANDBY</strong>

        <br>

        MESSAGE:
        <span id="message">Ready. Start the camera when safe.</span>

      </div>

    </section>

    <section class="panel">

      <h2>JOINT MONITORING</h2>

      <div class="joints">

        <div class="joint">
          <span class="joint-name">Base / CH5</span>
          <span class="angle" id="a0">115°</span>
        </div>

        <div class="joint">
          <span class="joint-name">Shoulder / CH4</span>
          <span class="angle" id="a1">100°</span>
        </div>

        <div class="joint">
          <span class="joint-name">Elbow / CH3</span>
          <span class="angle" id="a2">13°</span>
        </div>

        <div class="joint">
          <span class="joint-name">Wrist 1 / CH2</span>
          <span class="angle" id="a3">85°</span>
        </div>

        <div class="joint">
          <span class="joint-name">Wrist 2 / CH1</span>
          <span class="angle" id="a4">101°</span>
        </div>

        <div class="joint">
          <span class="joint-name">Claw / CH0</span>
          <span class="angle" id="a5">119°</span>
        </div>

      </div>

      <div class="info">

        <p>CONTROLLER: ESP32 DevKit</p>
        <p>SERVO DRIVER: PCA9685</p>
        <p>CONTROL: COMPUTER VISION</p>
        <p>PROTOCOL: HTTP / WiFi AP</p>
        <p>MODE: HAND GESTURE</p>

      </div>

    </section>

  </div>

</div>

<footer>
  RA06 ROBOTIC ARM CONTROL SYSTEM
  <br><br>
  ENGINEERED FOR PRECISION
</footer>

<script>

// =================================
// RA06 CAMERA AND GESTURE SYSTEM
// =================================

"use strict";

const video = document.getElementById("video");

const canvas = document.getElementById("output");

const ctx = canvas.getContext("2d");

const placeholder = document.getElementById("placeholder");

let hands = null;

let cameraStream = null;

let active = false;

let processing = false;

let animationId = null;

let lastSend = 0;

let lastBase = 115;

let lastShoulder = 100;

let lastClaw = 119;

// =================================
// DISPLAY MESSAGE
// =================================

function setMessage(message) {

  document.getElementById("message").textContent = message;

}

function clamp(value, low, high) {

  return Math.max(low, Math.min(high, value));

}

// =================================
// ESP32 COMMAND COMMUNICATION
// =================================

async function sendCommand(base, shoulder, claw) {

  const now = Date.now();

  if (now - lastSend < 150) return;

  lastSend = now;

  const url =
    `/gesture?base=${base}` +
    `&shoulder=${shoulder}` +
    `&claw=${claw}`;

  try {

    const response = await fetch(url, {
      cache: "no-store"
    });

    if (!response.ok) {
      throw new Error("HTTP " + response.status);
    }

    lastBase = base;

    lastShoulder = shoulder;

    lastClaw = claw;

  }

  catch (error) {

    setMessage("ESP32 communication error: " + error.message);

    document.getElementById("connection").textContent =
      "● ESP32 ERROR";

  }

}

// =================================
// FINGER DETECTION
// =================================

function fingerIsExtended(tip, pip, landmarks) {

  return landmarks[tip].y < landmarks[pip].y;

}

// =================================
// HAND GESTURE PROCESSING
// =================================

function processResults(results) {

  if (!active) return;

  ctx.clearRect(
    0, 0,
    canvas.width,
    canvas.height
  );

  if (results.image) {

    ctx.drawImage(
      results.image,
      0, 0,
      canvas.width,
      canvas.height
    );

  }

  if (
    !results.multiHandLandmarks ||
    results.multiHandLandmarks.length === 0
  ) {

    document.getElementById("gesture").textContent =
      "NO HAND";

    document.getElementById("visionStatus").textContent =
      "SEARCHING";

    return;

  }

  const landmarks = results.multiHandLandmarks[0];

  // DRAW HAND LANDMARKS

  drawConnectors(
    ctx,
    landmarks,
    HAND_CONNECTIONS,
    {
      color: "#00e5ff",
      lineWidth: 3
    }
  );

  drawLandmarks(
    ctx,
    landmarks,
    {
      color: "#ffffff",
      lineWidth: 1,
      radius: 3
    }
  );

  // PALM POSITION

  const x = landmarks[9].x;

  const y = landmarks[9].y;

  // BASE ANGLE: 95 TO 135

  let base = Math.round(135 - x * 40);

  base = clamp(base, 95, 135);

  // SHOULDER ANGLE: 85 TO 115

  let shoulder = Math.round(85 + y * 30);

  shoulder = clamp(shoulder, 85, 115);

  // FINGER DETECTION

  const fingerTips = [8, 12, 16, 20];

  const fingerPips = [6, 10, 14, 18];

  let extended = 0;

  for (let i = 0; i < 4; i++) {

    if (
      fingerIsExtended(
        fingerTips[i],
        fingerPips[i],
        landmarks
      )
    ) {

      extended++;

    }

  }

  // CLAW CONTROL

  let claw = lastClaw;

  let gestureName = "PARTIAL HAND";

  if (extended >= 3) {

    gestureName = "OPEN PALM";

    claw = 135;

  }

  else if (extended <= 1) {

    gestureName = "FIST";

    claw = 119;

  }

  document.getElementById("gesture").textContent =
    gestureName;

  document.getElementById("visionStatus").textContent =
    "HAND DETECTED";

  // SEND ONLY WHEN ANGLES CHANGE

  const changed =
    Math.abs(base - lastBase) >= 2 ||
    Math.abs(shoulder - lastShoulder) >= 2 ||
    claw !== lastClaw;

  if (changed) {

    sendCommand(base, shoulder, claw);

  }

}

// =================================
// CAMERA FRAME LOOP
// =================================

async function cameraFrame() {

  if (!active || !hands || processing) return;

  if (video.readyState >= HTMLMediaElement.HAVE_CURRENT_DATA) {

    processing = true;

    try {

      await hands.send({
        image: video
      });

    }

    catch (error) {

      setMessage("Tracking error: " + error.message);

      console.error(error);

    }

    finally {

      processing = false;

    }

  }

  if (active) {

    animationId = requestAnimationFrame(cameraFrame);

  }

}

// =================================
// START VISION
// =================================

async function startVision() {

  if (active) return;

  try {

    // CAMERA SECURITY CHECK

    if (!window.isSecureContext) {

      throw new Error(
        "Camera blocked. Configure Chrome's insecure-origin development setting for http://192.168.4.1 and restart Chrome."
      );

    }

    if (!navigator.mediaDevices ||
        !navigator.mediaDevices.getUserMedia) {

      throw new Error(
        "Camera API unavailable. Use an updated Chrome browser."
      );

    }

    // MEDIAPIPE LIBRARY CHECK

    if (typeof Hands === "undefined") {

      throw new Error(
        "Hands library not loaded. Check laptop internet connection and reload the dashboard."
      );

    }

    if (
      typeof drawConnectors === "undefined" ||
      typeof drawLandmarks === "undefined" ||
      typeof HAND_CONNECTIONS === "undefined"
    ) {

      throw new Error(
        "Drawing library not loaded. Check internet connection and reload."
      );

    }

    document.getElementById("visionStatus").textContent =
      "INITIALIZING";

    setMessage("Requesting camera permission...");

    placeholder.style.display = "none";

    // INITIALIZE MEDIAPIPE

    hands = new Hands({

      locateFile: function(file) {

        return "https://cdn.jsdelivr.net/npm/@mediapipe/hands/" + file;

      }

    });

    hands.setOptions({

      maxNumHands: 1,

      modelComplexity: 1,

      minDetectionConfidence: 0.7,

      minTrackingConfidence: 0.7

    });

    hands.onResults(processResults);

    // REQUEST LAPTOP CAMERA

    cameraStream = await navigator.mediaDevices.getUserMedia({

      video: {
        facingMode: "user",
        width: { ideal: 640 },
        height: { ideal: 480 }
      },

      audio: false

    });

    video.srcObject = cameraStream;

    await video.play();

    canvas.width = 640;

    canvas.height = 480;

    active = true;

    document.getElementById("visionStatus").textContent =
      "VISION ACTIVE";

    setMessage(
      "Camera active. Show one upright hand."
    );

    animationId = requestAnimationFrame(cameraFrame);

  }

  catch (error) {

    active = false;

    stopCameraTracks();

    placeholder.style.display = "flex";

    placeholder.textContent = error.message;

    document.getElementById("visionStatus").textContent =
      "CAMERA ERROR";

    setMessage(error.message);

    console.error(error);

  }

}

// =================================
// STOP CAMERA TRACKS
// =================================

function stopCameraTracks() {

  if (animationId !== null) {

    cancelAnimationFrame(animationId);

    animationId = null;

  }

  if (cameraStream) {

    cameraStream.getTracks().forEach(function(track) {

      track.stop();

    });

    cameraStream = null;

  }

  video.srcObject = null;

}

// =================================
// DISABLE CAMERA
// =================================

function stopVision() {

  active = false;

  stopCameraTracks();

  if (hands) {

    hands.close();

    hands = null;

  }

  ctx.clearRect(
    0, 0,
    canvas.width,
    canvas.height
  );

  placeholder.style.display = "flex";

  placeholder.innerHTML =
    "CAMERA OFFLINE<br>Press START VISION to activate hand tracking";

  document.getElementById("gesture").textContent =
    "WAITING";

  document.getElementById("visionStatus").textContent =
    "STANDBY";

  setMessage("Camera disabled.");

}

// =================================
// EMERGENCY STOP
// =================================

async function stopArm() {

  // DISABLE NEW GESTURE COMMANDS FIRST

  stopVision();

  try {

    const response = await fetch("/stop", {
      cache: "no-store"
    });

    if (!response.ok) {
      throw new Error("Stop request failed");
    }

    document.getElementById("gesture").textContent =
      "STOPPED";

    document.getElementById("visionStatus").textContent =
      "MOTION HALTED";

    setMessage(
      "Stop command sent. Servo targets held at current positions."
    );

  }

  catch (error) {

    alert("ESP32 connection lost. Check WiFi.");

  }

}

// =================================
// JOINT STATUS MONITORING
// =================================

async function updateStatus() {

  try {

    const response = await fetch("/status", {
      cache: "no-store"
    });

    if (!response.ok) {
      throw new Error("Status request failed");
    }

    const data = await response.json();

    document.getElementById("connection").textContent =
      "● ESP32 ONLINE";

    if (
      Array.isArray(data.angles) &&
      data.angles.length === 6
    ) {

      data.angles.forEach(function(angle, index) {

        document.getElementById("a" + index).textContent =
          angle + "°";

      });

    }

  }

  catch (error) {

    document.getElementById("connection").textContent =
      "● ESP32 OFFLINE";

  }

}

// =================================
// AUTOMATIC STATUS REFRESH
// =================================

updateStatus();

setInterval(updateStatus, 700);

</script>

</body>
</html>

)rawliteral";

#endif
