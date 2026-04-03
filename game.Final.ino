#define SERVO 11
#define GRIPPER_OPEN 1770
#define GRIPPER_CLOSE 1300
#define DRIVE_TIME 2500

#define MOTOR_A1 5
#define MOTOR_A2 6
#define MOTOR_B1 9
#define MOTOR_B2 10

int state = 0;
unsigned long actionTimer = 0;

void setup() {

  // Guarantees that the timer starts exactly when the robot begins
  actionTimer = millis();

  pinMode(SERVO, OUTPUT);

  pinMode(MOTOR_A1, OUTPUT);
  pinMode(MOTOR_A2, OUTPUT);
  pinMode(MOTOR_B1, OUTPUT);
  pinMode(MOTOR_B2, OUTPUT);

}

void loop() {
  
  if (state == 0) {

    gripper(GRIPPER_OPEN);

    driveForward();

    if(millis() > DRIVE_TIME) {
      stopMotors();
      state = 1;
      actionTimer = millis();
    }
  }

  if (state == 1) {

    gripper(GRIPPER_CLOSE);

    if (millis() - actionTimer > 1000) {
      state = 2;
    }
  }
}

// end loop

// Start motor functions

void driveForward() {
  digitalWrite(MOTOR_A1, LOW);
  digitalWrite(MOTOR_A2, HIGH);
  digitalWrite(MOTOR_B1, HIGH);
  digitalWrite(MOTOR_B2, LOW);
  
}

void stopMotors() {
  digitalWrite(MOTOR_A1, LOW);
  digitalWrite(MOTOR_A2, LOW);
  digitalWrite(MOTOR_B1, LOW);
  digitalWrite(MOTOR_B2, LOW);
}

// Servo function

void gripper (int newPulse) {

  static unsigned long timer = 0;
  static int pulse;

  if (millis() > timer) {

    if (newPulse > 0) {
      pulse = newPulse;
    }

    digitalWrite(SERVO, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(SERVO, LOW);

    timer = millis() + 20;
  }
}