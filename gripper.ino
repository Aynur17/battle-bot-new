#define SERVO 11
#define GRIPPER_OPEN 1770
#define GRIPPER_CLOSE 1300

int state = 0;
unsigned long actionTimer = 0;

void setup() {
  pinMode(SERVO, OUTPUT);

}

void loop() {
  // gripper state machine: state 0 = open | state 1 = close | state 2 = open

  if (state == 0) {
    gripper(GRIPPER_OPEN);

    if (millis() > 1000) {
      state = 1;
      actionTimer = millis();
    }
  }

  if (state == 1) {
    gripper(GRIPPER_CLOSE);

    if (millis() - actionTimer > 1000) {
      state = 2;
      actionTimer = millis();
    }
  }

  if (state == 2) {
    gripper(GRIPPER_OPEN);
  }
}

// SERVER PULSE FUNCTION

void gripper(int newPulse) {

  static unsigned long timer = 0;
  static int pulse;

  if(millis() > timer) {
    
    if (newPulse > 0) {
      pulse = newPulse;
    }

    digitalWrite(SERVO, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(SERVO, LOW);

    timer = millis() + 20;
  }
}