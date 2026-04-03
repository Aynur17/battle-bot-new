// RIGHT WHEEL:
const int MOTOR_A1 = 8;
const int MOTOR_A2 = 9;
// LEFT WHEEL:
const int MOTOR_B1 = 10;
const int MOTOR_B2 = 11;

// all in ms: i guess this is 1m (for foreward and backward) if not increase or decrease
int time1m = 4500;
// this is 600ms, for 90* turn, guess
int time90 = 600;

void setup() {
  pinMode(MOTOR_A1, OUTPUT);
  pinMode(MOTOR_A2, OUTPUT);
  pinMode(MOTOR_B1, OUTPUT);
  pinMode(MOTOR_B2, OUTPUT);
}

void stopMotors() {
  digitalWrite(MOTOR_A1, HIGH);
  digitalWrite(MOTOR_A2, HIGH);
  digitalWrite(MOTOR_B1, HIGH);
  digitalWrite(MOTOR_B2, HIGH);
}

// this makes it move foreward in a straight line. 
// motorb1 = left wheel
void forwardMove() {
  //LEFT WHEEL: B1 is off, B2 is on, so it spins foreward
  digitalWrite(MOTOR_B1, HIGH);
  digitalWrite(MOTOR_B2, LOW);
  //now RIGHT WHEEL A1 is on, A2 is off because the right motor is mirrored
  digitalWrite(MOTOR_A1, LOW);
  digitalWrite(MOTOR_A2, HIGH);
  //if both motors get the same signals (so both HIGH or LOW), the robot would spin instread of
  // moving straight bcs 1 motor is mirrored
}

void backwardMove() {
  // LEFT WHEEL
  digitalWrite(MOTOR_B1, LOW);
  digitalWrite(MOTOR_B2, HIGH);
  // RIGHT WHEEL. mirrored signals ensure both wheels move the robot backwards
  digitalWrite(MOTOR_A1, HIGH);
  digitalWrite(MOTOR_A2, LOW);
}

void leftTurn() {
  digitalWrite(MOTOR_A1, HIGH); // stopped
  digitalWrite(MOTOR_A2, HIGH); // stopped. right wheel is completely stopped.
  digitalWrite(MOTOR_B1, LOW); // left wheel moves foreward
  digitalWrite(MOTOR_B2, HIGH);
}

void rightTurn() {
  digitalWrite(MOTOR_A1, LOW); // right wheel moves foreward
  digitalWrite(MOTOR_A2, HIGH);
  digitalWrite(MOTOR_B1, HIGH); // left wheel stopped
  digitalWrite(MOTOR_B2, HIGH); // left wheel stopped
}

void forward1m() {
  forwardMove(); // start to move foreward
  delay(time1m); // delay enough time to cover 1meter (see above the estimated duration for 1 meter)
  stopMotors();
}

void backward1m() {
  backwardMove();
  delay(time1m);
  stopMotors(); // stop otherwise it keeps spinning
}

void left90() {
  leftTurn();
  delay(time90); // wait for it to turn 90*, estimated duration above
  stopMotors();
}

void right90() {
  rightTurn();
  delay(time90);
  stopMotors();
}

void loop() {
  forward1m(); // move forward 1 meter >
  delay(1000);  // stop and wait 1 sec

  left90(); // turn left 90* >
  delay(1000); // stop and wait 1 sec

  backward1m(); // move backwards 1 meter >
  delay(1000); // stop and wait 1 sec for clarity

  right90();
  delay(5000);
}