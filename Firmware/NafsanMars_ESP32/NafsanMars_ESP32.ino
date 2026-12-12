// ============================================================================
//  NAFSAN MARS R1 - ESP32 edition: 6-wheel rocker-bogie Mars rover, Bluetooth / Wi-Fi
// ============================================================================
//  Hardware : ESP32 NodeMCU-32S (USB-C) + PCA9685 servo board + 2 x DRV8833 motor drivers
//             6 TT gear motors on the 4 motor outputs:
//               M1 = left front + left middle (in parallel)    M3 = left rear
//               M2 = right front + right middle (in parallel)  M4 = right rear
//               (DRV8833 #1: IN1/IN2 <- PCA9685 8/9 = M1, IN3/IN4 <- 10/11 = M2
//                DRV8833 #2: IN1/IN2 <- PCA9685 12/13 = M3, IN3/IN4 <- 14/15 = M4)
//             4 x MG90S steering servos: S1 FL  S2 FR  S3 RL  S4 RR   (PCA9685 outputs 0..3)
//             2 x SG90 on the camera mast: S5 PAN (turns the head)  S6 TILT (looks up / down)
//             HC-SR04P "eyes" in the mast head: TRIG -> GPIO26, ECHO -> GPIO27, VCC -> 3V3
//             passive buzzer on GPIO25 = beeps and horn
//             2 x 18650 -> switch -> 5 V 5 A buck -> PCA9685 V+, DRV8833 VCC, ESP32 5V
//  Phone app: Android: PhoneApp/NafsanMars_Android.aia (App Inventor, Bluetooth)
//             iPhone : join Wi-Fi "NAFSAN-MARS-xxxx" (password nafsan123), open http://192.168.4.1
//  Arduino IDE: board "ESP32 Dev Module", Partition Scheme "Minimal SPIFFS (1.9MB APP with OTA)"
//
//  Commands:  F forward      B back        S stop
//             G forward + curve left       I forward + curve right
//             H back + curve left          J back + curve right
//             L turn left on the spot      R turn right on the spot
//             0..9 speed (slow..fast)      q fastest
//             P / O  mast: look left / right     U / u  mast: look up / down
//             N      mast: look straight ahead   K      look around (panorama)
//             C  calibrate: every servo to its centre (fit the horns in this pose)
//             V / v  horn on / off
//             A  auto explore (drives on its own, scans with the mast, avoids obstacles)
//             M  manual mode                     D  stop everything
//             #  app hello: turns on the connection-lost failsafe and the
//                distance telemetry "Eyes <cm> cm"
// ============================================================================
#include "nafsan_esp32.h"

// ---------------- calibration ----------------
// Fine trim in degrees, after the horns are fitted in calibrate pose 'C' (see the guide).
const float STEER_TRIM[4] = {0, 0, 0, 0};     // FL, FR, RL, RR
const float PAN_TRIM = 0;
const float TILT_TRIM = 0;
// If a wheel steers the wrong way when you send G (front wheels must point LEFT),
// flip its -1 to 1. Same for the mast: P must turn the head LEFT, U must look UP.
const float STEER_DIR[4] = {-1, -1, -1, -1};
const float PAN_DIR = 1;
const float TILT_DIR = -1;
// If a side drives backwards when you send F, flip it here (no rewiring needed).
const bool INVERT_LEFT = false;
const bool INVERT_RIGHT = false;

// ---------------- geometry (matches the 3D model) ----------------
const float WHEEL_X = 95.0;     // corner wheels are 95 mm in front of / behind the middle wheels
const float HALF_TRACK = 100.0; // wheel centre plane -> middle of the rover
const float CURVE_R = 420.0;    // turning radius of G / I / H / J (mm, to the rover's centre)
const float STEER_MAX = 45.0;   // tested collision-free range (CAD/check_fit.py)
const float PAN_MIN = -80, PAN_MAX = 80, TILT_MIN = -30, TILT_MAX = 35;

// ---------------- tuning ----------------
const uint32_t TICK_MS = 20;    // 50 Hz control loop
const float STEER_RATE = 5.0;   // fastest steering movement, degrees per tick
const float MAST_RATE = 3.0;    // mast, degrees per tick (smooth camera moves)
const float RAMP = 18;          // motor speed change per tick (soft start: easy on the gearboxes)
const uint32_t FAILSAFE_MS = 700;
const int STOP_CM = 15;         // manual mode: refuses to drive forward into walls
const int AVOID_CM = 30;        // auto mode: obstacle closer than this -> stop and scan

// ---------------- state ----------------
enum { MANUAL, EXPLORE, PANORAMA };
float steerCur[4] = {0}, steerTgt[4] = {0};
float panCur = 0, panTgt = 0, tiltCur = 0, tiltTgt = 0;
float pwmCur[2] = {0}, pwmTgt[2] = {0};   // left, right (-255..255)
float speedPwm = 190;
char driveCmd = 'S';
bool smartApp = false;
bool hornOn = false;
int mode = MANUAL;
int astep = 0;
uint32_t auntil = 0;
int scanLeft = 0, scanRight = 0;
uint32_t lastTelemetry = 0;

// ---------------- helpers ----------------
float approach(float cur, float tgt, float rate) { return cur + clampf(tgt - cur, -rate, rate); }
float degreesOf(float rad) { return rad * 180 / PI; }

void writeServos() {
  float us[6];
  for (int i = 0; i < 4; i++) us[i] = drv::angleUs(90 + STEER_DIR[i] * steerCur[i] + STEER_TRIM[i]);
  us[4] = drv::angleUs(90 + PAN_DIR * panCur + PAN_TRIM);
  us[5] = drv::angleUs(90 + TILT_DIR * tiltCur + TILT_TRIM);
  drv::servosUs(us, 6);
}

void motorsOut(float left, float right) {
  if (INVERT_LEFT) left = -left;
  if (INVERT_RIGHT) right = -right;
  drv::motor(1, left);
  drv::motor(3, left);
  drv::motor(2, right);
  drv::motor(4, right);
}

bool steerReady() {
  for (int i = 0; i < 4; i++)
    if (fabsf(steerCur[i] - steerTgt[i]) > 2.0f) return false;
  return true;
}

// Point the 4 corner wheels for a curve around a centre on the left (r > 0) or right (r < 0)
// of the rover, r = 0 means straight. Sets the motor speeds of the two sides to match.
void setCurve(float r, float dir) {               // dir: 1 forward, -1 back
  const float X[4] = {WHEEL_X, WHEEL_X, -WHEEL_X, -WHEEL_X};
  const float Y[4] = {HALF_TRACK, -HALF_TRACK, HALF_TRACK, -HALF_TRACK};
  float kL = 1, kR = 1;
  for (int i = 0; i < 4; i++) {
    float a = 0;
    if (r != 0) a = degreesOf(atanf(X[i] / (r - Y[i])));
    steerTgt[i] = clampf(a, -STEER_MAX, STEER_MAX);
  }
  if (r != 0) {                                   // outer side runs faster than the inner side
    float rl = fabsf(r - HALF_TRACK), rr = fabsf(r + HALF_TRACK);
    float rm = max(rl, rr);
    kL = rl / rm;
    kR = rr / rm;
  }
  pwmTgt[0] = dir * speedPwm * kL;
  pwmTgt[1] = dir * speedPwm * kR;
}

void setSpin(float dir) {                         // dir: 1 = turn left (anticlockwise seen from above)
  float a = degreesOf(atanf(WHEEL_X / HALF_TRACK));   // 43.5 deg: wheels on a circle
  steerTgt[0] = -a;
  steerTgt[1] = a;
  steerTgt[2] = a;
  steerTgt[3] = -a;
  float s = speedPwm * 0.85f;
  pwmTgt[0] = -dir * s;
  pwmTgt[1] = dir * s;
}

void stopMotors() {
  pwmTgt[0] = 0;
  pwmTgt[1] = 0;
}

void driveCommand(char c) {
  driveCmd = c;
  if (c == 'F') setCurve(0, 1);
  else if (c == 'B') setCurve(0, -1);
  else if (c == 'G') setCurve(CURVE_R, 1);
  else if (c == 'I') setCurve(-CURVE_R, 1);
  else if (c == 'H') setCurve(CURVE_R, -1);
  else if (c == 'J') setCurve(-CURVE_R, -1);
  else if (c == 'L') setSpin(1);
  else if (c == 'R') setSpin(-1);
  else {
    driveCmd = 'S';
    stopMotors();
  }
}

void hornOff() {
  hornOn = false;
  sound::off();
}

void showStatus() {
  if (mode == EXPLORE) showFace(FACE_AUTO);
  else if (mode == PANORAMA) showFace(FACE_BUSY);
  else if (phone::connected) showFace(FACE_READY);
  else showFace(FACE_ASLEEP);
}

void setMode(int m) {
  mode = m;
  astep = 0;
  auntil = 0;
  driveCommand('S');
  panTgt = 0;
  tiltTgt = 0;
  if (m != MANUAL) beep(80, 1800);
  showStatus();
}

// ---------------- commands ----------------
void handle(char c) {
  if (c >= '0' && c <= '9') {
    speedPwm = 110 + (c - '0') * 135 / 9;
    if (mode == MANUAL) driveCommand(driveCmd);
    return;
  }
  if (c == 'q') {
    speedPwm = 255;
    if (mode == MANUAL) driveCommand(driveCmd);
  } else if (c == 'P') panTgt = clampf(panTgt + 15, PAN_MIN, PAN_MAX);
  else if (c == 'O') panTgt = clampf(panTgt - 15, PAN_MIN, PAN_MAX);
  else if (c == 'U') tiltTgt = clampf(tiltTgt + 10, TILT_MIN, TILT_MAX);
  else if (c == 'u') tiltTgt = clampf(tiltTgt - 10, TILT_MIN, TILT_MAX);
  else if (c == 'N') {
    panTgt = 0;
    tiltTgt = 0;
  } else if (c == 'K') setMode(PANORAMA);
  else if (c == 'C') {
    setMode(MANUAL);
    for (int i = 0; i < 4; i++) {
      steerTgt[i] = 0;
      steerCur[i] = 0;
    }
    panTgt = panCur = 0;
    tiltTgt = tiltCur = 0;
    writeServos();
    beep(120, 2400);
  } else if (c == 'V') {
    if (!hornOn) sound::ring(880);
    hornOn = true;
  } else if (c == 'v') hornOff();
  else if (c == 'A') setMode(EXPLORE);
  else if (c == 'M') setMode(MANUAL);
  else if (c == 'D') {
    setMode(MANUAL);
    hornOff();
  } else if (c == '#') {
    smartApp = true;
    beep(60, 2600);
  } else if (strchr("FBSGIHJLR", c)) {
    if (mode != MANUAL) setMode(MANUAL);
    driveCommand(c);
  }
}

// ---------------- auto explore ----------------
// 0 cruise forward, mast sweeping   1 stopped, look left   2 look right   3 decide
// 4 turning on the spot             5 backing off
void explore(uint32_t now, int distanceCm) {
  if (astep == 0) {
    if (driveCmd != 'F') driveCommand('F');
    panTgt = 20.0f * sinf(now / 900.0f);         // look around while driving
    tiltTgt = -8;
    if (distanceCm < AVOID_CM) {
      driveCommand('S');
      beep(90, 1500);
      panTgt = 60;
      tiltTgt = 0;
      astep = 1;
      auntil = now + 700;
    }
  } else if (astep == 1) {
    if (now > auntil) {
      scanLeft = distanceCm;
      panTgt = -60;
      astep = 2;
      auntil = now + 1100;
    }
  } else if (astep == 2) {
    if (now > auntil) {
      scanRight = distanceCm;
      panTgt = 0;
      astep = 3;
    }
  } else if (astep == 3) {
    if (scanLeft < AVOID_CM && scanRight < AVOID_CM) {
      driveCommand('B');
      astep = 5;
      auntil = now + 1200;
    } else {
      driveCommand(scanLeft >= scanRight ? 'L' : 'R');
      astep = 4;
      auntil = now + 1500;
    }
  } else if (astep == 4) {
    if (now > auntil) {
      driveCommand('S');
      astep = 0;
    }
  } else if (astep == 5) {
    if (now > auntil) {
      driveCommand('L');
      astep = 4;
      auntil = now + 1500;
    }
  }
}

// a slow look around, like the real rover taking a panorama
const float PANO_P[] = {70, 70, 35, 0, -35, -70, -70, 0};
const float PANO_T[] = {10, -15, -15, 15, -15, -15, 10, 0};

void panorama(uint32_t now) {
  if (now > auntil) {
    if (astep >= 8) {
      setMode(MANUAL);
      return;
    }
    panTgt = PANO_P[astep];
    tiltTgt = PANO_T[astep];
    astep++;
    auntil = now + 900;
  }
}

// ---------------- start ----------------
void setup() {
  nafsanBegin();
  motorsOut(0, 0);
  writeServos();
  phone::start("MARS", handle);
  showStatus();
  chirps({1200, 1800, 2600}, 80, 30);
}

// 50 Hz control loop
uint32_t lastTick = 0;
bool wasConnected = false;
void loop() {
  nafsanPoll();
  uint32_t now = millis();
  if (now - lastTick < TICK_MS) return;
  lastTick = now;
  int distanceCm = sonar::cm();      // the sonar looks where the mast looks

  if (smartApp && now - lastTelemetry > 400) {
    lastTelemetry = now;
    phone::send(String("Eyes ") + (distanceCm >= 400 ? String("--") : String(distanceCm)) + " cm");
  }
  if (phone::connected != wasConnected) {
    wasConnected = phone::connected;
    if (!wasConnected) smartApp = false;
    showStatus();
  }
  // connection-lost failsafe (the app repeats a held button every 200 ms)
  if (smartApp && mode == MANUAL && driveCmd != 'S' && now - phone::lastCmd > FAILSAFE_MS) driveCommand('S');

  if (mode == EXPLORE) explore(now, distanceCm);
  else if (mode == PANORAMA) panorama(now);

  // safety: do not drive forward into something right in front of the eyes
  bool fwd = driveCmd == 'F' || driveCmd == 'G' || driveCmd == 'I';
  if (mode == MANUAL && fwd && fabsf(panCur) < 25 && distanceCm < STOP_CM) {
    driveCommand('S');
    beep(150, 1000);
  }

  // smooth servo moves
  for (int i = 0; i < 4; i++) steerCur[i] = approach(steerCur[i], steerTgt[i], STEER_RATE);
  panCur = approach(panCur, panTgt, MAST_RATE);
  tiltCur = approach(tiltCur, tiltTgt, MAST_RATE);
  writeServos();

  // motors only run once the wheels point the right way (important when going into a spin)
  bool ready = steerReady();
  for (int s = 0; s < 2; s++) {
    float tgt = ready ? pwmTgt[s] : 0;
    pwmCur[s] += clampf(tgt - pwmCur[s], -RAMP, RAMP);
  }
  motorsOut(pwmCur[0], pwmCur[1]);
}
