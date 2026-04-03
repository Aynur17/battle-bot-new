// FINAL GRAB IT MILLIS()
#define DRIVE_TIME 2000
#define GRIPPER_OPEN 1770
#define GRIPPER_CLOSE 1300

#define SERVO 12

// LEFT MOTOR:
const int MOTOR_A1 = 3;
const int MOTOR_A2 = 5;
// RIGHT MOTOR:
const int MOTOR_B1 = 6;
const int MOTOR_B2 = 9;

#define DRIVE_TIME 1500

int state = 0; // tells what step is being executed, and initial state is 0
unsigned long actionTimer = 0; // stores when the current action started

void setup() {
  // put your setup code here, to run once:
  pinMode(SERVO, OUTPUT);
  pinMode(MOTOR_A1, OUTPUT);
  pinMode(MOTOR_A2, OUTPUT);
  pinMode(MOTOR_B1, OUTPUT);
  pinMode(MOTOR_B2, OUTPUT);

  //actionTimer = millis();

  // no separate gripper state needed here because state 0 already sets the starting position

}

void loop() {
  // stage 0: drive to the cone 25 cms
  switch(state) {
    case 0:
      gripper(GRIPPER_OPEN);
      driveForward();

      if (millis() - actionTimer > DRIVE_TIME) {
        stopMotors();
        state = 1;
        actionTimer = millis();
      }
      break;
  
      case 1: // state 1: grab cone
      gripper(GRIPPER_CLOSE);

      // millis() - actionTimer calculates how long the current action has been running
      if (millis() - actionTimer > 1000) {
        state = 2;
        actionTimer = millis();
      }
      break;

      case 2: // state 2: drive with cone
      gripper(GRIPPER_CLOSE);
      driveForward();

      if (millis() - actionTimer > DRIVE_TIME) {
        stopMotors();
        state = 3;
        actionTimer = millis();
      }
      break;

      case 3: // state 3: release cone
      gripper(GRIPPER_OPEN);
      break;
  }
}
// start motor functions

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

  // Servo function:

  void gripper(int newPulse) { // As long as those pulses continue, the servo actively holds its position.
    
    static unsigned long timer = 0; // when the next servo pulse should happen
    static int pulse;

    if(millis() > 0) { // updates the pulse length
      pulse = newPulse;
    }

    digitalWrite(SERVO, HIGH); // start servo pulse
    delayMicroseconds(pulse);
    digitalWrite(SERVO, LOW);

    timer = millis() + 20; // next pulse 20 ms later. the gripper is high for 1770ms, low for 20 ms
  }