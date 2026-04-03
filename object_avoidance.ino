#include <Adafruit_NeoPixel.h>

#define LED_PIN 11
#define NUM_LEDS 4

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// Calibrated forward movement - left wheel slightly slower
// Battle Bot V0.3 - fixes drifting right
// A1=D3 (left fwd PWM), A2=D5 (left rev)
// B1=D6 (right fwd PWM), B2=D9 (right rev)

// LEFT MOTOR:
const int MOTOR_A1 = 3;
const int MOTOR_A2 = 5;
// RIGHT MOTOR:
const int MOTOR_B1 = 6;
const int MOTOR_B2 = 9;

const int LEFT_SPEED_FORWARD = 245;
const int LEFT_SPEED_BACKWARD = 247;

const int RIGHT_SPEED_FORWARD = 255;
const int RIGHT_SPEED_BACKWARD = 255;

const int sensorPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
int weights[8] = {-350,-250,-150,-50,50,150,250,350};


float Kp = 3;
int threshold = 500;
int lastError = 0;

const float speedMul = 1;

void setup() {
  pinMode(MOTOR_A1, OUTPUT);
  pinMode(MOTOR_A2, OUTPUT);
  pinMode(MOTOR_B1, OUTPUT);
  pinMode(MOTOR_B2, OUTPUT);

  for (int i = 0; i < 8; i++) pinMode(sensorPins[i], INPUT);

  stopMotors();
  Serial.begin(9600);

  // leds
  strip.begin();
  strip.show(); // LEDs off
}

void stopMotors() {
  digitalWrite(MOTOR_A1, LOW);
  digitalWrite(MOTOR_A2, LOW);

  digitalWrite(MOTOR_B1, LOW);
  digitalWrite(MOTOR_B2, LOW);
}

int readLinePosition() {
  long sum = 0;
  long total = 0;

  for (int i = 0; i < 8; i++) {
    int raw = analogRead(sensorPins[i]);

    int v = raw - threshold;
    if (v < 0) v = 0; 

    sum += (long)v * weights[i];
    total += v;
  }

  if (total < 50) return 9999;
  return (int)(sum / total);
}

void loop() {
  int error = readLinePosition();

  if (error == 9999) {
    int spin = (lastError >= 0) ? 120 : -120;

    int left  = constrain(LEFT_SPEED_FORWARD  - spin, 0, 255);
    int right = constrain(RIGHT_SPEED_FORWARD + spin, 0, 255);

    analogWrite(MOTOR_A2, left);
    digitalWrite(MOTOR_A1, LOW);

    analogWrite(MOTOR_B1, right);
    digitalWrite(MOTOR_B2, LOW);

    delay(20);
    return;
  }

  lastError = error;

  int correction = (int)(error * Kp);
  //correction = constrain(correction, -180, 180);

  int leftSpeed  = LEFT_SPEED_FORWARD  - correction;
  int rightSpeed = RIGHT_SPEED_FORWARD + correction;

  leftSpeed  = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);

  leftSpeed  = (int)(leftSpeed  * speedMul);
  rightSpeed = (int)(rightSpeed * speedMul);

  analogWrite(MOTOR_A2, leftSpeed);
  digitalWrite(MOTOR_A1, LOW);

  analogWrite(MOTOR_B1, rightSpeed);
  digitalWrite(MOTOR_B2, LOW);

  updateLEDs(leftSpeed, rightSpeed);

  delay(10);
}

// led logic

void updateLEDs(int leftSpeed, int rightSpeed) {

  // TURN LEFT
  if (rightSpeed > leftSpeed + 20) {
    // LEFT indicator
    strip.setPixelColor(0, strip.Color(255,150,0)); // left back
    strip.setPixelColor(3, strip.Color(255,150,0)); // left front

    strip.setPixelColor(1, 0);
    strip.setPixelColor(2, 0);
  }

  // TURN RIGHT
  else if (leftSpeed > rightSpeed + 20) {
    // RIGHT indicator
    strip.setPixelColor(1, strip.Color(255,150,0)); // right back
    strip.setPixelColor(2, strip.Color(255,150,0)); // right front

    strip.setPixelColor(0, 0);
    strip.setPixelColor(3, 0);
  }

  // STRAIGHT
  else {
    // White front LEDs ON
    strip.setPixelColor(2, strip.Color(255,255,255));
    strip.setPixelColor(3, strip.Color(255,255,255));

    // Back LEDs OFF
    strip.setPixelColor(0, 0);
    strip.setPixelColor(1, 0);
  }

  strip.show();
}

