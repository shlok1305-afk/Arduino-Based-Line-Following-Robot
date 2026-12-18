// Arduino Uno Autonomous Line Following Robot
// AI-assisted reference reconstruction; NOT the original firmware.
// Original wiring, sensor calibration and PWM settings are unavailable.
// Proposed pin mapping and values below require verification on hardware.
//
// Assumes two digital IR sensors straddle a narrow black track:
//   neither sees black -> straight (also possible when the line is lost)
//   left only          -> steer left
//   right only         -> steer right
//   both see black     -> stop (wide line/intersection/ambiguous state)
// Two digital sensors cannot reliably distinguish every lost-line condition.
// If your sensors instead both see black when centered, set
// CENTER_IS_BOTH_BLACK to true and recalibrate before operation.
// Test with wheels lifted, a verified motor/power circuit and a physical
// means of disconnecting motor power. Do not run unattended.

#include <Arduino.h>

// Proposed Arduino Uno pin mapping for an L298N module.
const uint8_t IR_LEFT = 2;
const uint8_t IR_RIGHT = 4;
const uint8_t ENA = 5;   // Left motor PWM
const uint8_t ENB = 6;   // Right motor PWM
const uint8_t IN1 = 7;
const uint8_t IN2 = 8;
const uint8_t IN3 = 9;
const uint8_t IN4 = 10;

// Adjust for actual module output and sensor placement.
const uint8_t BLACK_LEVEL = LOW;
const bool CENTER_IS_BOTH_BLACK = false;
const bool LEFT_FORWARD_HIGH = true;
const bool RIGHT_FORWARD_HIGH = true;

// Illustrative PWM values (0-255); not measured performance settings.
const uint8_t STRAIGHT_PWM = 120;
const uint8_t TURN_INNER_PWM = 65;
const uint8_t TURN_OUTER_PWM = 125;
const unsigned long SAMPLE_MS = 10;
const unsigned long LOG_MS = 200;
const uint8_t STABLE_SAMPLES = 3;

enum Motion { STOPPED, FORWARD, STEER_LEFT, STEER_RIGHT };
Motion currentMotion = STOPPED;
Motion candidateMotion = STOPPED;
uint8_t candidateCount = 0;
unsigned long lastSample = 0;
unsigned long lastLog = 0;

Motion classify(bool leftBlack, bool rightBlack) {
  if (leftBlack && !rightBlack) return STEER_LEFT;
  if (!leftBlack && rightBlack) return STEER_RIGHT;
  if (leftBlack == CENTER_IS_BOTH_BLACK) return FORWARD;
  return STOPPED;
}

void setMotor(uint8_t enable, uint8_t inA, uint8_t inB,
              uint8_t speed, bool forwardHigh) {
  if (speed == 0) {
    analogWrite(enable, 0);
    digitalWrite(inA, LOW);
    digitalWrite(inB, LOW);
    return;
  }
  digitalWrite(inA, forwardHigh ? HIGH : LOW);
  digitalWrite(inB, forwardHigh ? LOW : HIGH);
  analogWrite(enable, speed);
}

void applyMotion(Motion motion) {
  uint8_t left = 0;
  uint8_t right = 0;
  switch (motion) {
    case FORWARD:
      left = right = STRAIGHT_PWM;
      break;
    case STEER_LEFT:
      left = TURN_INNER_PWM;
      right = TURN_OUTER_PWM;
      break;
    case STEER_RIGHT:
      left = TURN_OUTER_PWM;
      right = TURN_INNER_PWM;
      break;
    case STOPPED:
      break;
  }
  setMotor(ENA, IN1, IN2, left, LEFT_FORWARD_HIGH);
  setMotor(ENB, IN3, IN4, right, RIGHT_FORWARD_HIGH);
  currentMotion = motion;
}

const char* motionName(Motion motion) {
  switch (motion) {
    case FORWARD: return "FORWARD";
    case STEER_LEFT: return "LEFT CORRECTION";
    case STEER_RIGHT: return "RIGHT CORRECTION";
    default: return "STOP";
  }
}

void setup() {
  // Disable driver outputs before setting direction pins.
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);
  applyMotion(STOPPED);
  Serial.begin(9600);
  Serial.println("LFR reference firmware - verify calibration before use");
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSample < SAMPLE_MS) return;
  lastSample = now;

  const bool leftBlack = digitalRead(IR_LEFT) == BLACK_LEVEL;
  const bool rightBlack = digitalRead(IR_RIGHT) == BLACK_LEVEL;
  const Motion observed = classify(leftBlack, rightBlack);

  // Stop immediately on an ambiguous stop state. Require stable samples
  // before starting or changing direction to reduce sensor chatter.
  if (observed == STOPPED) {
    candidateMotion = STOPPED;
    candidateCount = 0;
    if (currentMotion != STOPPED) applyMotion(STOPPED);
  } else {
    if (observed != candidateMotion) {
      candidateMotion = observed;
      candidateCount = 1;
    } else if (candidateCount < STABLE_SAMPLES) {
      ++candidateCount;
    }
    if (candidateCount >= STABLE_SAMPLES &&
        currentMotion != candidateMotion) {
      applyMotion(candidateMotion);
    }
  }

  if (now - lastLog >= LOG_MS) {
    lastLog = now;
    Serial.print("Left black: ");
    Serial.print(leftBlack);
    Serial.print(" | Right black: ");
    Serial.print(rightBlack);
    Serial.print(" | Motion: ");
    Serial.println(motionName(currentMotion));
  }
}
