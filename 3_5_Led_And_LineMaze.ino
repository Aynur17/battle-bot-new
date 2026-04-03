// LEFT MOTOR:
const int MOTOR_A1 = 8;
const int MOTOR_A2 = 9;
// RIGHT MOTOR:
const int MOTOR_B1 = 10;
const int MOTOR_B2 = 11;

// rotation sensors: every hole passing = 1 click
const int ROTATION_SENSOR_R1 = 2; // LEFT MOTOR
const int ROTATION_SENSOR_R2 = 3; // RIGHT MOTOR

// distance sensor pins (the eyes)
const int TRIG = 5;
const int ECHO = 6;

// using interrupts (sensor counters).
// volatile means that the value can change anytime
volatile int leftClicks = 0;
volatile int rightClicks = 0;

// millis timing. didn't use delay() becs that'd stop everything, but it should drive and think at the same time.
// 
unsigned long previousMillis = 0; // at the beginning, time is 0
const long interval = 10; // how often check sensors in ms

void setup() {
  pinMode(MOTOR_A1, OUTPUT);
  pinMode(MOTOR_A2, OUTPUT);
  pinMode(MOTOR_B1, OUTPUT);
  pinMode(MOTOR_B2, OUTPUT);

  pinMode(ROTATION_SENSOR_R1, INPUT);
  pinMode(ROTATION_SENSOR_R2, INPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Serial.begin(9600);

  attachInterrupt(digitalPinToInterrupt(ROTATION_SENSOR_R1), counterLeftClick, RISING);
  attachInterrupt(digitalPinToInterrupt(ROTATION_SENSOR_R2), counterRightClick, RISING);
}

void loop() {
  unsigned long currentMillis = millis(); // meaning "how many ms passed since the board was powered on"
// if the current millis - previousm millis are higher or equal to interval
  if(currentMillis - previousMillis >= interval) { // check to see if 10ms passed since the last time the code was ran
    previousMillis = currentMillis;  // reset the timer,so it starts counting 10 ms again. without this: condition = always true after the 1st time.

    driveForward(); // Robot keeps moving forward
    checkForObstacle(); // Robot keeps checking if there's an obstacle
  }
}

  void counterLeftClick() {
    leftClicks++; // Runs automatically when hole passes sensor
  }

  void counterRightClick() {
    rightClicks++; // Runs automatically when hole passes sensor
  }

  void driveForward() {
    digitalWrite(MOTOR_A1, LOW);
    digitalWrite(MOTOR_A2, HIGH);
    digitalWrite(MOTOR_B1, HIGH);
    digitalWrite(MOTOR_B2, LOW);
  }

  void leftMotorForward() {
    digitalWrite(MOTOR_A1, LOW);
    digitalWrite(MOTOR_A2, HIGH);
    digitalWrite(MOTOR_B1, HIGH);
    digitalWrite(MOTOR_B2, HIGH);
  }

  void rightMotorForward() {
    digitalWrite(MOTOR_A1, HIGH);
    digitalWrite(MOTOR_A2, HIGH);
    digitalWrite(MOTOR_B1, HIGH);
    digitalWrite(MOTOR_B2, LOW);
  }

  void stopMotors() {
    digitalWrite(MOTOR_A1, HIGH);
    digitalWrite(MOTOR_A2, HIGH);
    digitalWrite(MOTOR_B1, HIGH);
    digitalWrite(MOTOR_B2, HIGH);
  }
  // Now it can: drive forward continuously, count wheel clicks, run code every 10ms.

// START OBJECT AVOIDANCE CHECK: is there an object: if no continue if yes avoid it
  long getDistance() {
    digitalWrite (TRIG, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG, LOW);

    long duration = pulseIn(ECHO, HIGH);
    long distance = duration * 0.034 / 2;

    return distance;
  }

  void checkForObstacle() {
    long distance = getDistance();
    Serial.println(distance);

    if(distance < 20) {
      stopMotors();
      delay(500);
      avoidObject();
    }
  }

  void avoidObject() {

    rightMotorForward(); // right wheel moves because left is stopped
    rightClicks = 0;
    while(rightClicks < 54);
    stopMotors();
    delay(500);

    driveForward();
    leftClicks = 0;
    while(leftClicks < 100); // to move forward past the object
    stopMotors();
    delay(500);

    leftMotorForward();
    leftClicks = 0;
    while(leftClicks < 17);
    stopMotors();


    driveForward();
    leftClicks = 0;
    while(leftClicks < 100);
    stopMotors();
    delay(500);

    leftMotorForward();
    leftClicks = 0;
    while(leftClicks < 17);
    stopMotors();

    driveForward();
    leftClicks = 0;
    while(leftClicks < 100); // to move forward past the object
    stopMotors();
    delay(500);

    rightMotorForward(); // right wheel moves because left is stopped
    rightClicks = 0;
    while(rightClicks < 54);
    stopMotors();
    delay(500);
  }